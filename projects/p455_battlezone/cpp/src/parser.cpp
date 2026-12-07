#include "app.hpp"

#include <cctype>

using namespace std;

string upperCopy(const string &text) {
    string result = text;
    for (size_t i = 0; i < result.size(); i += 1) {
        result[i] = static_cast<char>(toupper(result[i]));
    }
    return result;
}

bool isIdToken(const string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char value = text[i];
        bool letter = (value >= 'A' && value <= 'Z') ||
                      (value >= 'a' && value <= 'z');
        bool digit = value >= '0' && value <= '9';
        if (!letter && !digit && value != '_') {
            return false;
        }
    }
    return true;
}

bool isIntToken(const string &text) {
    size_t start = 0;
    if (text.empty()) {
        return false;
    }
    if (text[0] == '-') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    for (size_t i = start; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

ParsedCommand splitLine(const string &line) {
    ParsedCommand parsed;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        size_t start = pos;
        while (pos < line.size() && !isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        string token = line.substr(start, pos - start);
        if (parsed.command.empty()) {
            parsed.command = upperCopy(token);
        } else {
            parsed.args.push_back(token);
        }
    }
    return parsed;
}

int parseBounded(const string &token, int low, int high) {
    if (!isIntToken(token)) {
        throw EngineError("ARG");
    }
    size_t start = token[0] == '-' ? 1 : 0;
    bool negative = start == 1;
    long long value = 0;
    while (start < token.size()) {
        value = value * 10 + (token[start] - '0');
        if (value > 1000000000LL) {
            throw EngineError("ARG");
        }
        start += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw EngineError("ARG");
    }
    return static_cast<int>(value);
}

string parseTeam(const string &token) {
    string value = upperCopy(token);
    if (value != "A" && value != "B") {
        throw EngineError("TEAM");
    }
    return value;
}

string parseType(const string &token) {
    string value = upperCopy(token);
    if (value != "LT" && value != "MT" && value != "HT") {
        throw EngineError("TYPE");
    }
    return value;
}

string parseKind(const string &token) {
    string value = upperCopy(token);
    if (value != "REP" && value != "AMMO" && value != "SHLD") {
        throw EngineError("KIND");
    }
    return value;
}

void expectArgs(const vector<string> &args, size_t count) {
    if (args.size() != count) {
        throw EngineError("SYNTAX");
    }
}
