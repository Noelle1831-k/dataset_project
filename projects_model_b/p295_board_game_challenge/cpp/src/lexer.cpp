#include "common.hpp"
#include <sstream>

namespace engine {

std::string uppercase(std::string value) {
    for (char &ch : value) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    return value;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

static bool split_field(const std::string &token, std::string &key, std::string &value) {
    const std::size_t equal = token.find('=');
    if (equal == std::string::npos || equal == 0 || equal + 1 == token.size()) return false;
    key = token.substr(0, equal);
    value = token.substr(equal + 1);
    return true;
}

bool decode_fields(const std::vector<std::string> &tokens,
                   const std::vector<std::string> &allowed,
                   std::unordered_map<std::string, std::string> &fields) {
    fields.clear();
    for (const std::string &token : tokens) {
        std::string key;
        std::string value;
        if (!split_field(token, key, value)) return false;
        if (std::find(allowed.begin(), allowed.end(), key) == allowed.end()) return false;
        if (fields.find(key) != fields.end()) return false;
        fields[key] = value;
    }
    return true;
}

bool decode_int(const std::string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) return false;
    i64 value = 0;
    for (char ch : text) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) return false;
        value = value * 10 + (ch - '0');
        if (value > high) return false;
    }
    if (value < low || value > high) return false;
    out = value;
    return true;
}

bool decode_id(const std::string &text, std::string &out) {
    if (text.empty() || text.size() > 24) return false;
    if (!std::isalnum(static_cast<unsigned char>(text[0]))) return false;
    for (char ch : text) {
        if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') return false;
    }
    out = text;
    return true;
}

bool decode_choice(const std::string &text, const std::vector<std::string> &choices, std::string &out) {
    if (std::find(choices.begin(), choices.end(), text) == choices.end()) return false;
    out = text;
    return true;
}

bool require_fields(const std::unordered_map<std::string, std::string> &fields,
                    const std::vector<std::string> &keys) {
    for (const std::string &key : keys) {
        if (fields.find(key) == fields.end()) return false;
    }
    return true;
}

}  // namespace engine
