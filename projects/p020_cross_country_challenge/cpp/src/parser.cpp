#include "app.hpp"

#include <cctype>

using namespace std;

bool tokenizeLine(const std::string &line, vector<string> &tokens) {
    tokens.clear();
    if (line.size() > MAX_LINE) {
        return false;
    }
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() &&
               isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() &&
               !isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return true;
}

bool parseInteger(const string &token, long long &value) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
    }
    if (index == token.size()) {
        return false;
    }
    long long parsed = 0;
    while (index < token.size()) {
        char character = token[index];
        if (character < '0' || character > '9') {
            return false;
        }
        parsed = parsed * 10 + (character - '0');
        if (parsed > 9000000000000000LL) {
            return false;
        }
        index += 1;
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool parseRange(const string &token, long long minimum,
                long long maximum, long long &value) {
    long long parsed = 0;
    if (!parseInteger(token, parsed)) {
        return false;
    }
    if (parsed < minimum || parsed > maximum) {
        return false;
    }
    value = parsed;
    return true;
}

bool validId(const string &token) {
    if (token.size() < 1 || token.size() > 16) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        char character = token[index];
        bool alpha = (character >= 'A' && character <= 'Z') ||
                     (character >= 'a' && character <= 'z');
        bool digit = character >= '0' && character <= '9';
        if (!alpha && !digit && character != '_') {
            return false;
        }
    }
    return true;
}

int terrainCode(int progress) {
    int segment = progress / 100;
    return segment % 4;
}

int terrainBp(int progress) {
    static const int values[4] = {10000, 7000, 5500, 8000};
    return values[terrainCode(progress)];
}
