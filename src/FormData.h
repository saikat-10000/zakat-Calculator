// ============================================================================
//  FormData.h
//  Reads the form the web page sends, e.g.  "goldWeight=10&unit=bhori"
//
//  [ENCAPSULATION] the map of fields is private; others use get()/getNumber().
// ============================================================================
#pragma once

#include <map>
#include <string>

class FormData {
private:
    std::map<std::string, std::string> fields;

    static std::string urlDecode(const std::string& text);

public:
    explicit FormData(const std::string& body);

    // Text value, or "" if the field is missing.
    std::string get(const std::string& key) const;

    // Number value. Empty field -> 0. Not a number -> throws an error.
    double getNumber(const std::string& key, const std::string& label) const;
};
