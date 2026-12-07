#include "app.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>

namespace app {
namespace {

bool chars_ok(const std::string &value, int limit) {
    if (value.empty() || static_cast<int>(value.size()) > limit) {
        return false;
    }
    for (char ch : value) {
        if (!(std::isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

}

std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string part;
    while (stream >> part) {
        tokens.push_back(part);
    }
    return tokens;
}

bool parse_uint(const std::string &token, int upper, int &out) {
    if (token.empty()) {
        return false;
    }
    long long value = 0;
    for (char ch : token) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > upper) {
            return false;
        }
    }
    out = static_cast<int>(value);
    return true;
}

bool valid_id(const std::string &value) {
    return chars_ok(value, 12);
}

bool valid_lang(const std::string &value) {
    return chars_ok(value, 10);
}

bool valid_tag(const std::string &value) {
    return chars_ok(value, 12);
}

bool parse_tags(const std::string &token, std::vector<std::string> &out) {
    out.clear();
    if (token == "-") {
        return true;
    }
    std::vector<std::string> parts;
    std::string current;
    for (char ch : token) {
        if (ch == ',') {
            parts.push_back(current);
            current.clear();
        } else {
            current.push_back(ch);
        }
    }
    parts.push_back(current);
    if (parts.size() > 8) {
        return false;
    }
    std::sort(parts.begin(), parts.end());
    for (size_t i = 0; i < parts.size(); ++i) {
        if (!valid_tag(parts[i])) {
            return false;
        }
        if (i > 0 && parts[i] == parts[i - 1]) {
            return false;
        }
    }
    out = parts;
    return true;
}

bool parse_size(const std::string &token, int &out) {
    if (!parse_uint(token, 100000, out)) {
        return false;
    }
    return out >= 1;
}

bool parse_score(const std::string &token, int &out) {
    return parse_uint(token, 100, out);
}

bool parse_bound(const std::string &token, int &out) {
    return parse_uint(token, 100000, out);
}

bool parse_k(const std::string &token, int &out) {
    if (!parse_uint(token, 100, out)) {
        return false;
    }
    return out >= 1;
}

std::string tag_csv(const std::vector<std::string> &tags) {
    if (tags.empty()) {
        return "-";
    }
    std::string result;
    for (size_t i = 0; i < tags.size(); ++i) {
        if (i > 0) {
            result.push_back(',');
        }
        result += tags[i];
    }
    return result;
}

}
