#include "app.hpp"

const char *const MODE_NAMES[3] = {"S", "T", "M"};
const char *const TRACK_NAMES[4] = {"PLAIN", "ALPINE", "COASTAL", "URBAN"};
const char *const WEATHER_NAMES[3] = {"CLEAR", "WET", "STORM"};

std::string to_upper(const std::string &text) {
    std::string out = text;
    for (size_t i = 0; i < out.size(); i += 1) {
        out[i] = (char)std::toupper((unsigned char)out[i]);
    }
    return out;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string word;
    while (stream >> word) {
        tokens.push_back(word);
    }
    return tokens;
}

bool parse_int(const std::string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > INT_LIMIT) {
            return false;
        }
    }
    out = value * sign;
    return true;
}

bool parse_bounded(const std::string &text, long long low, long long high, int &out) {
    long long value = 0;
    if (!parse_int(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = (int)value;
    return true;
}

int index_of(const char *const *table, int count, const std::string &text) {
    std::string upper = to_upper(text);
    for (int i = 0; i < count; i += 1) {
        if (upper == table[i]) {
            return i;
        }
    }
    return -1;
}

int mode_index(const std::string &text) {
    return index_of(MODE_NAMES, 3, text);
}

int track_index(const std::string &text) {
    return index_of(TRACK_NAMES, 4, text);
}

int weather_index(const std::string &text) {
    return index_of(WEATHER_NAMES, 3, text);
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > 31) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        if (text[i] == ' ' || text[i] == '\t') {
            return false;
        }
    }
    return true;
}
