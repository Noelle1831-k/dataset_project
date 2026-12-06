#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

std::string toUpperText(const std::string &text) {
    std::string upper;
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            upper.push_back(static_cast<char>(ch - 32));
        } else {
            upper.push_back(ch);
        }
    }
    return upper;
}

bool parseIntStrict(const std::string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t start = 0;
    if (tok[0] == '-') {
        start = 1;
        if (tok.size() == 1) {
            return false;
        }
    }
    long long value = 0;
    for (size_t i = start; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            value = 1000000000000LL;
        }
    }
    if (tok[0] == '-') {
        value = -value;
    }
    out = value;
    return true;
}

bool parseScalar(const std::string &tok, long long lo, long long hi, long long &out) {
    long long value = 0;
    if (!parseIntStrict(tok, value)) {
        return false;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = value;
    return true;
}

bool parseId(const std::string &tok, std::string &out) {
    if (tok.empty() || tok.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_') {
            return false;
        }
    }
    out = tok;
    return true;
}

static int digitValue(char ch) {
    if (ch >= '0' && ch <= '9') {
        return ch - '0';
    }
    if (ch >= 'a' && ch <= 'f') {
        return ch - 'a' + 10;
    }
    if (ch >= 'A' && ch <= 'F') {
        return ch - 'A' + 10;
    }
    return -1;
}

bool parseHexColor(const std::string &tok, int &out) {
    std::string body = tok;
    if (!body.empty() && body[0] == '#') {
        body = body.substr(1);
    }
    if (body.size() != 6) {
        return false;
    }
    int packed = 0;
    for (size_t i = 0; i < 6; i += 1) {
        int pos = digitValue(body[i]);
        if (pos < 0) {
            return false;
        }
        packed = packed * 16 + pos;
    }
    out = packed;
    return true;
}

std::string hexText(int packed) {
    static const char *digits = "0123456789ABCDEF";
    std::string text = "#";
    for (int shift = 20; shift >= 0; shift -= 4) {
        int value = (packed >> shift) & 0xF;
        text.push_back(digits[value]);
    }
    return text;
}

int channelOf(int packed, int shift) {
    return (packed >> shift) & 0xFF;
}

int packColor(int red, int green, int blue) {
    return red * 65536 + green * 256 + blue;
}
