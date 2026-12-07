#include "app.hpp"

namespace parser {

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::string buf;
    for (std::size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!buf.empty()) {
                parts.push_back(buf);
                buf.clear();
            }
        } else {
            buf.push_back(ch);
        }
    }
    if (!buf.empty()) {
        parts.push_back(buf);
    }
    return parts;
}

bool parseSigned(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    long long sign = 1;
    std::size_t i = 0;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        i = 1;
        if (text.size() == 1) {
            return false;
        }
    }
    long long total = 0;
    while (i < text.size()) {
        char c = text[i];
        if (c < '0' || c > '9') {
            return false;
        }
        total = total * 10 + (c - '0');
        if (total > 100000000) {
            return false;
        }
        i += 1;
    }
    value = sign * total;
    return true;
}

bool parseRange(const std::string &text, int low, int high, int &value) {
    long long parsed = 0;
    if (!parseSigned(text, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool isIdent(const std::string &text) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    char head = text[0];
    bool headOk = (head >= 'a' && head <= 'z') || (head >= 'A' && head <= 'Z') || head == '_';
    if (!headOk) {
        return false;
    }
    for (std::size_t i = 1; i < text.size(); i += 1) {
        char ch = text[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool isMission(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool inSet(const std::string &text, const std::vector<std::string> &allowed) {
    for (std::size_t i = 0; i < allowed.size(); i += 1) {
        if (allowed[i] == text) {
            return true;
        }
    }
    return false;
}

}
