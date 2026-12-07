// ============================================================================
//  Json.h - tiny helpers to write JSON text (no external library needed)
// ============================================================================
#pragma once

#include <cstdio>
#include <string>

namespace Json {

// Put a string inside quotes and escape special characters.
inline std::string quote(const std::string& s) {
    std::string out = "\"";
    for (unsigned char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n";  break;
            case '\r': out += "\\r";  break;
            case '\t': out += "\\t";  break;
            default:
                if (c < 0x20) {
                    char buf[8];
                    std::snprintf(buf, sizeof buf, "\\u%04x", c);
                    out += buf;
                } else {
                    out += static_cast<char>(c);
                }
        }
    }
    return out + "\"";
}

// Number with 2 decimal places.
inline std::string number(double v) {
    char buf[64];
    std::snprintf(buf, sizeof buf, "%.2f", v);
    return buf;
}

inline std::string error(const std::string& msg) {
    return "{\"ok\":false,\"error\":" + quote(msg) + "}";
}

}  // namespace Json
