// ============================================================================
//  HttpServer.h
//  A very small web server written with plain sockets (no extra library).
//  It lets the browser (our GUI) talk to the C++ code.
//
//  [ABSTRACTION]   main.cpp only says  server.get("/", handler)  and
//                  server.run(). All socket details are hidden in here.
//  [ENCAPSULATION] the socket, port and route table are private.
// ============================================================================
#pragma once

#include <functional>
#include <map>
#include <string>

#ifdef _WIN32
  #ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
  #endif
  #ifndef NOMINMAX
    #define NOMINMAX
  #endif
  #include <winsock2.h>
  #include <ws2tcpip.h>
  using socket_t = SOCKET;
#else
  using socket_t = int;
#endif

struct HttpRequest {
    std::string method;   // GET / POST
    std::string path;     // /api/calculate
    std::string body;     // data sent by the browser
};

struct HttpResponse {
    int status = 200;
    std::string contentType = "text/html; charset=utf-8";
    std::string body;
};

class HttpServer {
public:
    using Handler = std::function<HttpResponse(const HttpRequest&)>;

    // allowOutside = false : only this computer can open the page (default)
    // allowOutside = true  : anyone on the internet can (used on a cloud host)
    explicit HttpServer(int port, bool allowOutside = false);
    ~HttpServer();

    // Objects that own a socket must not be copied.
    HttpServer(const HttpServer&) = delete;
    HttpServer& operator=(const HttpServer&) = delete;

    void get(const std::string& path, Handler handler);
    void post(const std::string& path, Handler handler);

    bool start();   // open the port; returns false on failure
    void run();     // wait for browsers forever

    int getPort() const { return port; }

private:
    int port;
    bool allowOutside;
    socket_t listener;
    bool socketsReady;
    std::map<std::string, Handler> routes;   // key: "GET /path"

    void handleClient(socket_t client);
    HttpResponse dispatch(const HttpRequest& request) const;
    static std::string statusText(int status);
};
