#include "app.hpp"

void tokenize(const std::string &line, std::vector<std::string> &out) {
    out.clear();
    std::string buffer;
    for (size_t i = 0; i < line.size(); i++) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' ||
            ch == '\v' || ch == '\f') {
            if (!buffer.empty()) {
                out.push_back(buffer);
                buffer.clear();
            }
        } else {
            buffer.push_back(ch);
        }
    }
    if (!buffer.empty()) {
        out.push_back(buffer);
    }
}

bool parse_int(const std::string &tok, int &value) {
    if (tok.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (tok[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    for (size_t i = start; i < tok.size(); i++) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    long long parsed = 0;
    const long long limit = 1000000000LL;
    for (size_t i = start; i < tok.size(); i++) {
        parsed = parsed * 10 + (tok[i] - '0');
        if (parsed > limit) {
            parsed = limit;
        }
    }
    if (negative) {
        parsed = -parsed;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool valid_id(const std::string &tok) {
    if (tok.empty()) {
        return false;
    }
    return tok[0] != '#';
}

bool valid_type(const std::string &tok) {
    return tok == "MALWARE" || tok == "INTRUSION" || tok == "PHISHING" ||
           tok == "DDOS" || tok == "EXFIL";
}

bool severity_in_range(int value) {
    return value >= 1 && value <= 5;
}

bool score_in_range(int value) {
    return value >= 0 && value <= 1000;
}
