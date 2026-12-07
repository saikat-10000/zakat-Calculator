// ============================================================================
//  HttpServer.cpp
//  Works on Windows (Winsock) and Linux/macOS (POSIX sockets).
// ============================================================================
#include "HttpServer.h"
#include "Json.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>

#ifndef ZAKAT_NO_THREADS
  #include <thread>
#endif

#ifdef _WIN32
  #define CLOSE_SOCKET closesocket
  static const socket_t BAD_SOCKET = INVALID_SOCKET;
#else
  #include <arpa/inet.h>
  #include <netinet/in.h>
  #include <sys/socket.h>
  #include <sys/time.h>
  #include <unistd.h>
  #define CLOSE_SOCKET close
  static const socket_t BAD_SOCKET = -1;
#endif

namespace {
const std::size_t MAX_REQUEST = 1024 * 1024;   // 1 MB is far more than we need

void setReceiveTimeout(socket_t s, int seconds) {
#ifdef _WIN32
    DWORD ms = seconds * 1000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&ms), sizeof ms);
#else
    timeval tv{};
    tv.tv_sec = seconds;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
#endif
}

void sendAll(socket_t s, const std::string& data) {
    std::size_t sent = 0;
    while (sent < data.size()) {
        const int n = send(s, data.c_str() + sent, static_cast<int>(data.size() - sent), 0);
        if (n <= 0) return;
        sent += static_cast<std::size_t>(n);
    }
}

std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}
}  // namespace

// ---------------------------------------------------------------------------
HttpServer::HttpServer(int portNumber, bool outside)
    : port(portNumber), allowOutside(outside), listener(BAD_SOCKET), socketsReady(false) {
#ifdef _WIN32
    WSADATA wsa;
    socketsReady = (WSAStartup(MAKEWORD(2, 2), &wsa) == 0);
#else
    socketsReady = true;
#endif
}

HttpServer::~HttpServer() {
    if (listener != BAD_SOCKET) CLOSE_SOCKET(listener);
#ifdef _WIN32
    if (socketsReady) WSACleanup();
#endif
}

void HttpServer::get(const std::string& path, Handler handler) {
    routes["GET " + path] = std::move(handler);
}

void HttpServer::post(const std::string& path, Handler handler) {
    routes["POST " + path] = std::move(handler);
}

bool HttpServer::start() {
    if (!socketsReady) return false;

    listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener == BAD_SOCKET) return false;

    int yes = 1;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&yes), sizeof yes);

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(allowOutside ? INADDR_ANY : INADDR_LOOPBACK);
    address.sin_port = htons(static_cast<unsigned short>(port));

    if (bind(listener, reinterpret_cast<sockaddr*>(&address), sizeof address) != 0) return false;
    if (listen(listener, 16) != 0) return false;
    return true;
}

void HttpServer::run() {
    while (true) {
        socket_t client = accept(listener, nullptr, nullptr);
        if (client == BAD_SOCKET) continue;
#ifdef ZAKAT_NO_THREADS
        handleClient(client);
#else
        // Each browser connection gets its own thread, so one slow
        // connection never blocks the others.
        std::thread([this, client] { handleClient(client); }).detach();
#endif
    }
}

void HttpServer::handleClient(socket_t client) {
    setReceiveTimeout(client, 5);

    std::string raw;
    char buffer[4096];
    std::size_t headerEnd = std::string::npos;

    // 1. read until the end of the headers ("\r\n\r\n")
    while (headerEnd == std::string::npos) {
        const int n = recv(client, buffer, sizeof buffer, 0);
        if (n <= 0 || raw.size() > MAX_REQUEST) { CLOSE_SOCKET(client); return; }
        raw.append(buffer, static_cast<std::size_t>(n));
        headerEnd = raw.find("\r\n\r\n");
    }

    // 2. first line: "POST /api/calculate HTTP/1.1"
    HttpRequest request;
    std::istringstream head(raw.substr(0, headerEnd));
    std::string line, version;
    std::getline(head, line);
    std::istringstream(line) >> request.method >> request.path >> version;
    const std::size_t q = request.path.find('?');
    if (q != std::string::npos) request.path.erase(q);

    // 3. headers: we only need Content-Length
    std::size_t contentLength = 0;
    while (std::getline(head, line)) {
        const std::size_t colon = line.find(':');
        if (colon == std::string::npos) continue;
        if (toLower(line.substr(0, colon)) == "content-length") {
            contentLength = static_cast<std::size_t>(std::strtoul(line.c_str() + colon + 1, nullptr, 10));
        }
    }
    if (contentLength > MAX_REQUEST) { CLOSE_SOCKET(client); return; }

    // 4. read the body
    const std::size_t bodyStart = headerEnd + 4;
    while (raw.size() - bodyStart < contentLength) {
        const int n = recv(client, buffer, sizeof buffer, 0);
        if (n <= 0) break;
        raw.append(buffer, static_cast<std::size_t>(n));
    }
    request.body = raw.substr(bodyStart, contentLength);

    // 5. find the right handler and send back the answer
    const HttpResponse response = dispatch(request);
    std::ostringstream out;
    out << "HTTP/1.1 " << response.status << ' ' << statusText(response.status) << "\r\n"
        << "Content-Type: " << response.contentType << "\r\n"
        << "Content-Length: " << response.body.size() << "\r\n"
        << "Cache-Control: no-store\r\n"
        << "Connection: close\r\n\r\n"
        << response.body;
    sendAll(client, out.str());
    CLOSE_SOCKET(client);
}

HttpResponse HttpServer::dispatch(const HttpRequest& request) const {
    const auto it = routes.find(request.method + " " + request.path);
    if (it == routes.end()) {
        return {404, "text/plain; charset=utf-8", "404 - Page not found"};
    }
    try {
        return it->second(request);
    } catch (const std::invalid_argument& e) {           // wrong user input
        return {400, "application/json", Json::error(e.what())};
    } catch (const std::exception& e) {                  // unexpected problem
        return {500, "application/json", Json::error(std::string("Server error: ") + e.what())};
    }
}

std::string HttpServer::statusText(int status) {
    switch (status) {
        case 200: return "OK";
        case 400: return "Bad Request";
        case 404: return "Not Found";
        default:  return "Internal Server Error";
    }
}
