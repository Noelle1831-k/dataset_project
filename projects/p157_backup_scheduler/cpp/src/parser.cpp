#include "app.hpp"
#include <cctype>
#include <sstream>

std::string upperCopy(const std::string &text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); i += 1) {
        result[i] = static_cast<char>(std::toupper(
            static_cast<unsigned char>(result[i])));
    }
    return result;
}

bool parseLine(const std::string &line, std::string &cmd,
               std::vector<std::string> &args) {
    args.clear();
    std::istringstream stream(line);
    std::string token;
    if (!(stream >> token)) {
        return false;
    }
    cmd = upperCopy(token);
    while (stream >> token) {
        args.push_back(token);
    }
    return true;
}

bool parseIntToken(const std::string &text, int low, int high,
                   int &value, std::string &err) {
    if (text.empty()) {
        err = "ERR SYNTAX";
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (start >= text.size()) {
        err = "ERR SYNTAX";
        return false;
    }
    long long number = 0;
    bool huge = false;
    for (std::size_t i = start; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            err = "ERR SYNTAX";
            return false;
        }
        number = number * 10 + (text[i] - '0');
        if (number > 1000000000LL) {
            huge = true;
        }
    }
    if (negative) {
        number = -number;
    }
    if (huge || number < low || number > high) {
        err = "ERR RANGE";
        return false;
    }
    value = static_cast<int>(number);
    err.clear();
    return true;
}

bool parseEnum(const std::string &text, const std::vector<std::string> &allowed,
               std::string &value, std::string &err) {
    std::string upper = upperCopy(text);
    if (std::find(allowed.begin(), allowed.end(), upper) == allowed.end()) {
        err = "ERR RANGE";
        return false;
    }
    value = upper;
    err.clear();
    return true;
}

bool parseName(const std::string &text, std::string &value, std::string &err) {
    if (text.empty() || text.size() > 24) {
        err = "ERR RANGE";
        return false;
    }
    value = text;
    err.clear();
    return true;
}
