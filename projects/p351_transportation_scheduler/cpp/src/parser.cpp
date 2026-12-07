#include "app.hpp"

#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> parts;
    std::string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    return parts;
}

bool parseInteger(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    for (std::size_t i = start; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    try {
        value = std::stoll(text);
    } catch (...) {
        return false;
    }
    return true;
}

bool parseIntToken(const std::string &text, long long low, long long high, int &value) {
    long long parsed = 0;
    if (!parseInteger(text, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool validName(const std::string &text) {
    if (text.size() < 1 || text.size() > 31) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool validMode(const std::string &text) {
    return text == "WALK" || text == "BUS" || text == "METRO" || text == "CAR" || text == "BIKE";
}

int modeRank(const std::string &mode) {
    if (mode == "METRO") {
        return 0;
    }
    if (mode == "BUS") {
        return 1;
    }
    if (mode == "BIKE") {
        return 2;
    }
    if (mode == "CAR") {
        return 3;
    }
    if (mode == "WALK") {
        return 4;
    }
    return 99;
}
