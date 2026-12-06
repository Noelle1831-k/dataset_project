#include "app.hpp"

void fail(const std::string &code) {
    std::printf("ERR %s\n", code.c_str());
}

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n')) {
            i += 1;
        }
        std::size_t start = i;
        while (i < line.size() && line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
            i += 1;
        }
        if (i > start) {
            tokens.push_back(line.substr(start, i - start));
        }
    }
    return tokens;
}

bool validName(const std::string &tok) {
    if (tok.empty() || tok.size() > static_cast<std::size_t>(MAX_NAME)) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); ++i) {
        char ch = tok[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parseInteger(const std::string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (tok[0] == '+' || tok[0] == '-') {
        negative = tok[0] == '-';
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = start; i < tok.size(); ++i) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<long long>(ch - '0');
        if (value > INT_LIMIT) {
            return false;
        }
    }
    out = negative ? -value : value;
    return true;
}

bool parseCols(const std::string &tok, std::vector<std::string> &names, std::string &errCode) {
    std::vector<std::string> raw;
    std::string current;
    for (std::size_t i = 0; i < tok.size(); ++i) {
        if (tok[i] == ',') {
            raw.push_back(current);
            current.clear();
        } else {
            current.push_back(tok[i]);
        }
    }
    raw.push_back(current);
    if (raw.size() > static_cast<std::size_t>(MAX_COLS)) {
        errCode = ERR_TOO_MANY;
        return false;
    }
    names.clear();
    for (std::size_t i = 0; i < raw.size(); ++i) {
        const std::string &part = raw[i];
        if (!validName(part)) {
            errCode = ERR_BAD_NAME;
            return false;
        }
        for (std::size_t j = 0; j < names.size(); ++j) {
            if (names[j] == part) {
                errCode = ERR_DUP_COL;
                return false;
            }
        }
        names.push_back(part);
    }
    return true;
}
