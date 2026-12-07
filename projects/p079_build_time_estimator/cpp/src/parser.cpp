#include "app.hpp"

#include <cctype>
#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_nonneg(const std::string &text, ll &value) {
    if (text.empty() || text.size() > 18) {
        return false;
    }
    ll parsed = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
        parsed = parsed * 10 + static_cast<ll>(ch - '0');
    }
    value = parsed;
    return true;
}

bool parse_positive(const std::string &text, ll &value) {
    ll parsed = 0;
    if (!parse_nonneg(text, parsed)) {
        return false;
    }
    if (parsed <= 0) {
        return false;
    }
    value = parsed;
    return true;
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

int field_index(const std::string &name) {
    if (name == "modules") {
        return 0;
    }
    if (name == "loc") {
        return 1;
    }
    if (name == "complexity") {
        return 2;
    }
    if (name == "team") {
        return 3;
    }
    return -1;
}

bool in_range(ll value, ll low, ll high) {
    if (value < low) {
        return false;
    }
    if (value > high) {
        return false;
    }
    return true;
}

bool valid_field_value(int index, ll value) {
    if (index == 0) {
        return in_range(value, 0, 10000);
    }
    if (index == 1) {
        return in_range(value, 0, 100000000);
    }
    if (index == 2) {
        return in_range(value, 1, 100);
    }
    if (index == 3) {
        return in_range(value, 1, 256);
    }
    return false;
}
