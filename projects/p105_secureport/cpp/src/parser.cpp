#include "app.hpp"

namespace parser {

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    std::istringstream reader(line);
    string word;
    while (reader >> word) {
        tokens.push_back(word);
    }
    return tokens;
}

bool isDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool isAlnum(char ch) {
    if (isDigit(ch)) {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    return ch >= 'A' && ch <= 'Z';
}

bool parseInt(const string &text, long long &out) {
    size_t index = 0;
    bool negative = false;
    if (index < text.size() && (text[index] == '+' || text[index] == '-')) {
        negative = text[index] == '-';
        index += 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long value = 0;
    bool overflow = false;
    for (; index < text.size(); index += 1) {
        char ch = text[index];
        if (!isDigit(ch)) {
            return false;
        }
        int digit = ch - '0';
        if (!overflow) {
            if (value > (LLONG_MAX - digit) / 10) {
                overflow = true;
            } else {
                value = value * 10 + digit;
            }
        }
    }
    if (overflow) {
        out = negative ? LLONG_MIN : LLONG_MAX;
    } else {
        out = negative ? -value : value;
    }
    return true;
}

bool validId(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    if (!isAlnum(text[0])) {
        return false;
    }
    for (size_t index = 1; index < text.size(); index += 1) {
        char ch = text[index];
        if (!isAlnum(ch) && ch != '-') {
            return false;
        }
    }
    return true;
}

bool validProto(const string &text) {
    return text == "TCP" || text == "UDP";
}

bool validAction(const string &text) {
    return text == "ALLOW" || text == "BLOCK";
}

bool validVerdict(const string &text) {
    return text == "OK" || text == "DENY";
}

bool isField(const string &text) {
    return text == "score" || text == "action" || text == "proto";
}

bool inBounds(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool portInRange(long long value) {
    return inBounds(value, limits::PORT_MIN, limits::PORT_MAX);
}

bool scoreInRange(long long value) {
    return inBounds(value, 0, limits::MAX_SCORE);
}

bool bytesInRange(long long value) {
    return inBounds(value, 0, limits::MAX_BYTES);
}

}  // namespace parser
