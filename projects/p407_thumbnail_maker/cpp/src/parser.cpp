#include "app.hpp"
#include <sstream>

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool validId(const std::string &text) {
    if (text.size() < 1 || text.size() > 15) {
        return false;
    }
    for (char ch : text) {
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

int parseUint(const std::string &text, int low, int high, bool &ok) {
    ok = false;
    if (text.empty()) {
        return 0;
    }
    long long value = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 100000000LL) {
            return 0;
        }
    }
    if (value < low || value > high) {
        return 0;
    }
    ok = true;
    return static_cast<int>(value);
}

static int hexPair(const std::string &text, int start) {
    int value = 0;
    for (int i = start; i < start + 2; ++i) {
        char ch = text[static_cast<size_t>(i)];
        int digit = 0;
        if (ch >= '0' && ch <= '9') {
            digit = ch - '0';
        } else if (ch >= 'a' && ch <= 'f') {
            digit = ch - 'a' + 10;
        } else {
            digit = ch - 'A' + 10;
        }
        value = value * 16 + digit;
    }
    return value;
}

bool parseColor(const std::string &text, Color &color) {
    if (text.size() != 7 || text[0] != '#') {
        return false;
    }
    for (size_t i = 1; i < text.size(); ++i) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'f';
        bool upper = ch >= 'A' && ch <= 'F';
        if (!digit && !lower && !upper) {
            return false;
        }
    }
    color.r = hexPair(text, 1);
    color.g = hexPair(text, 3);
    color.b = hexPair(text, 5);
    return true;
}

std::string parseKind(const std::string &text) {
    if (text == "text" || text == "shape") {
        return text;
    }
    return "";
}

std::string parseFormat(const std::string &text) {
    if (text == "png" || text == "jpg" || text == "webp") {
        return text;
    }
    return "";
}

std::string parseFilter(const std::string &text) {
    if (text == "grayscale" || text == "warm" || text == "cool"
        || text == "bright" || text == "contrast" || text == "vintage") {
        return text;
    }
    return "";
}

bool parseLabel(const std::string &text, std::string &label) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        if (ch < 33 || ch > 126) {
            return false;
        }
    }
    label = text;
    return true;
}
