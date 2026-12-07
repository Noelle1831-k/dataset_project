#include "app.hpp"

#include <cctype>
#include <sstream>

namespace parser {

ParsedLine parseCommand(const std::string &line) {
    ParsedLine parsed;
    std::istringstream stream(line);
    std::string token;
    if (!(stream >> token)) {
        return parsed;
    }
    for (char &letter : token) {
        letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    }
    parsed.command = token;
    while (stream >> token) {
        parsed.args.push_back(token);
    }
    return parsed;
}

bool parseInteger(const std::string &token, int low, int high, int &value) {
    if (token.empty()) {
        return false;
    }
    int index = 0;
    int sign = 1;
    if (token[index] == '+' || token[index] == '-') {
        if (token[index] == '-') {
            sign = -1;
        }
        index += 1;
    }
    if (index >= static_cast<int>(token.size())) {
        return false;
    }
    long long number = 0;
    for (; index < static_cast<int>(token.size()); index += 1) {
        char digit = token[index];
        if (digit < '0' || digit > '9') {
            return false;
        }
        number = number * 10 + (digit - '0');
        if (number > 1000000) {
            return false;
        }
    }
    number *= sign;
    if (number < low || number > high) {
        return false;
    }
    value = static_cast<int>(number);
    return true;
}

bool parsePair(const std::vector<std::string> &args, int low_a, int high_a,
               int low_b, int high_b, int &first, int &second) {
    if (args.size() != 2) {
        return false;
    }
    if (!parseInteger(args[0], low_a, high_a, first)) {
        return false;
    }
    return parseInteger(args[1], low_b, high_b, second);
}

bool parseSingle(const std::vector<std::string> &args, int low, int high,
                 int &value) {
    if (args.size() != 1) {
        return false;
    }
    return parseInteger(args[0], low, high, value);
}

bool hasNoArgs(const std::vector<std::string> &args) {
    return args.empty();
}

}  // namespace parser
