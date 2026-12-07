// ============================================================================
//  FormData.cpp
// ============================================================================
#include "FormData.h"

#include <cctype>
#include <cmath>
#include <cstdlib>
#include <sstream>
#include <stdexcept>

FormData::FormData(const std::string& body) {
    std::istringstream in(body);
    std::string pair;
    while (std::getline(in, pair, '&')) {
        if (pair.empty()) continue;
        const std::size_t eq = pair.find('=');
        const std::string key = urlDecode(pair.substr(0, eq));
        const std::string value = (eq == std::string::npos) ? "" : urlDecode(pair.substr(eq + 1));
        fields[key] = value;
    }
}

std::string FormData::urlDecode(const std::string& text) {
    std::string out;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] == '+') {
            out += ' ';
        } else if (text[i] == '%' && i + 2 < text.size() &&
                   std::isxdigit(static_cast<unsigned char>(text[i + 1])) &&
                   std::isxdigit(static_cast<unsigned char>(text[i + 2]))) {
            out += static_cast<char>(std::strtol(text.substr(i + 1, 2).c_str(), nullptr, 16));
            i += 2;
        } else {
            out += text[i];
        }
    }
    return out;
}

std::string FormData::get(const std::string& key) const {
    const auto it = fields.find(key);
    return it == fields.end() ? "" : it->second;
}

double FormData::getNumber(const std::string& key, const std::string& label) const {
    std::string value = get(key);
    // remove spaces and thousands separators like "1,50,000"
    std::string clean;
    for (char c : value) {
        if (c != ',' && !std::isspace(static_cast<unsigned char>(c))) clean += c;
    }
    if (clean.empty()) return 0.0;

    char* end = nullptr;
    const double number = std::strtod(clean.c_str(), &end);
    if (end == clean.c_str() || *end != '\0' || !std::isfinite(number)) {
        throw std::invalid_argument("\"" + label + "\" must be a number.");
    }
    return number;
}
