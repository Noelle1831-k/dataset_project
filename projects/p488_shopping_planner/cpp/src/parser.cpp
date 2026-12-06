#include "app.hpp"

int splitWs(const string &line, vector<string> &out) {
    out.clear();
    string current;
    for (size_t pos = 0; pos < line.size(); ++pos) {
        char ch = line[pos];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                out.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        out.push_back(current);
    }
    return (int)out.size();
}

ParseResult parseIntStrict(const string &token, int low, int high) {
    ParseResult result;
    result.status = 1;
    result.value = 0;
    if (token.empty()) {
        return result;
    }
    for (size_t pos = 0; pos < token.size(); ++pos) {
        if (token[pos] < '0' || token[pos] > '9') {
            return result;
        }
    }
    long long value = 0;
    for (size_t pos = 0; pos < token.size(); ++pos) {
        value = value * 10 + (token[pos] - '0');
        if (value > INT_CAP) {
            result.status = 2;
            return result;
        }
    }
    if (value < low || value > high) {
        result.status = 2;
        return result;
    }
    result.status = 0;
    result.value = (int)value;
    return result;
}

bool validWord(const string &token, int maxLen) {
    if (token.empty() || (int)token.size() > maxLen) {
        return false;
    }
    for (size_t pos = 0; pos < token.size(); ++pos) {
        char ch = token[pos];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (digit || upper || lower || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

int requireInt(const string &token, int low, int high, bool &ok) {
    ParseResult parsed = parseIntStrict(token, low, high);
    ok = false;
    if (parsed.status == 1) {
        printf("ERR ARG\n");
        return 0;
    }
    if (parsed.status == 2) {
        printf("ERR RANGE\n");
        return 0;
    }
    ok = true;
    return parsed.value;
}

int requireCapacity(const string &token, bool &ok) {
    return requireInt(token, 1, 1000, ok);
}

int requireZone(const string &token, bool &ok) {
    return requireInt(token, 0, 999, ok);
}

int requirePriority(const string &token, bool &ok) {
    return requireInt(token, 0, 9, ok);
}
