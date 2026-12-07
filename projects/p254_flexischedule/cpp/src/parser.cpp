#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::string cur = "";
    int i = 0;
    while (i < (int)line.size()) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!cur.empty()) {
                parts.push_back(cur);
                cur = "";
            }
        } else {
            cur.push_back(ch);
        }
        i += 1;
    }
    if (!cur.empty()) {
        parts.push_back(cur);
    }
    return parts;
}

bool isInt(const std::string &text) {
    if (text.empty()) {
        return false;
    }
    int start = 0;
    if (text[0] == '-') {
        start = 1;
    }
    if (start >= (int)text.size()) {
        return false;
    }
    for (int i = start; i < (int)text.size(); i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

bool toInt(const std::string &text, int &out) {
    if (!isInt(text)) {
        return false;
    }
    int sign = 1;
    int idx = 0;
    if (text[0] == '-') {
        sign = -1;
        idx = 1;
    }
    long long acc = 0;
    while (idx < (int)text.size()) {
        acc = acc * 10 + (text[idx] - '0');
        if (acc > 2147483647LL) {
            return false;
        }
        idx += 1;
    }
    out = (int)(acc * sign);
    return true;
}

bool parseRange(const std::string &text, int low, int high, int &out) {
    int val = 0;
    if (!toInt(text, val)) {
        return false;
    }
    if (val < low || val > high) {
        return false;
    }
    out = val;
    return true;
}

bool parsePositive(const std::string &text, int &out) {
    int val = 0;
    if (!toInt(text, val)) {
        return false;
    }
    if (val <= 0) {
        return false;
    }
    out = val;
    return true;
}

bool parseFlag(const std::string &text, int &out) {
    int val = 0;
    if (!toInt(text, val)) {
        return false;
    }
    if (val != 0 && val != 1) {
        return false;
    }
    out = val;
    return true;
}

bool validName(const std::string &text) {
    if (text.empty()) {
        return false;
    }
    for (int i = 0; i < (int)text.size(); i++) {
        char ch = text[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            return false;
        }
    }
    return true;
}

std::string toUpper(const std::string &text) {
    std::string out = text;
    for (int i = 0; i < (int)out.size(); i++) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = (char)(out[i] - 32);
        }
    }
    return out;
}
