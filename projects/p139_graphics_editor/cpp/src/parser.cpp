#include "app.hpp"

namespace gfx {

static bool isAlphaChar(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    return ch >= 'A' && ch <= 'Z';
}

static bool isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> out;
    std::size_t start = 0;
    std::size_t end = line.size();
    std::size_t hash = line.find('#');
    if (hash != std::string::npos) {
        end = hash;
    }
    while (start < end) {
        while (start < end && (line[start] == ' ' || line[start] == '\t' || line[start] == '\r')) {
            start += 1;
        }
        if (start >= end) {
            break;
        }
        std::size_t stop = start;
        while (stop < end && !(line[stop] == ' ' || line[stop] == '\t' || line[stop] == '\r')) {
            stop += 1;
        }
        out.push_back(line.substr(start, stop - start));
        start = stop;
    }
    return out;
}

bool isValidId(const std::string &tok) {
    if (tok.empty() || tok.size() > MAX_ID) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); ++i) {
        char ch = tok[i];
        if (!(isAlphaChar(ch) || isDigitChar(ch) || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool isValidToken(const std::string &tok) {
    if (tok.empty() || tok == "-" || tok.size() > MAX_TOKEN) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); ++i) {
        char ch = tok[i];
        if (ch == '#' || ch == ' ' || ch == '\t' || ch == '\r') {
            return false;
        }
    }
    return true;
}

bool parseIntStrict(const std::string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        if (tok.size() == 1) {
            return false;
        }
        start = 1;
    }
    for (std::size_t i = start; i < tok.size(); ++i) {
        if (!isDigitChar(tok[i])) {
            return false;
        }
    }
    long long value = 0;
    std::size_t pos = start;
    while (pos < tok.size()) {
        value = value * 10 + static_cast<long long>(tok[pos] - '0');
        pos += 1;
    }
    if (tok[0] == '-') {
        value = -value;
    }
    out = value;
    return true;
}

bool parseRanged(const std::string &tok, long long lo, long long hi, long long &out) {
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

bool splitRow(const std::vector<std::string> &parts, std::size_t count, std::vector<std::string> &args) {
    args.clear();
    if (parts.size() != count + 1) {
        return false;
    }
    for (std::size_t i = 1; i < parts.size(); ++i) {
        args.push_back(parts[i]);
    }
    return true;
}

}
