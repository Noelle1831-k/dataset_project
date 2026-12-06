#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> toks;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        std::size_t start = i;
        while (i < line.size() && !std::isspace((unsigned char)line[i])) {
            i += 1;
        }
        toks.push_back(line.substr(start, i - start));
    }
    return toks;
}

bool parseInteger(const std::string &tok, long long &out) {
    if (tok.size() == 0 || tok.size() > 10) {
        return false;
    }
    std::size_t start = 0;
    if (tok[0] == '-') {
        start = 1;
        if (tok.size() == 1) {
            return false;
        }
    }
    for (std::size_t i = start; i < tok.size(); i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    long long value = 0;
    for (std::size_t i = start; i < tok.size(); i += 1) {
        value = value * 10 + (tok[i] - '0');
    }
    if (start == 1) {
        value = -value;
    }
    if (value < -MAX_INT || value > MAX_INT) {
        return false;
    }
    out = value;
    return true;
}

bool isWord(const std::string &tok, std::size_t limit) {
    if (tok.size() == 0 || tok.size() > limit) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        unsigned char ch = (unsigned char)tok[i];
        if (std::isalnum(ch) || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool parseSkills(const std::string &tok, std::vector<std::string> &out) {
    if (tok.size() == 0 || tok.size() > 140) {
        return false;
    }
    std::vector<std::string> parts;
    std::size_t start = 0;
    while (start <= tok.size()) {
        std::size_t pos = tok.find(',', start);
        if (pos == std::string::npos) {
            parts.push_back(tok.substr(start));
            break;
        }
        parts.push_back(tok.substr(start, pos - start));
        start = pos + 1;
    }
    if (parts.size() < 1 || parts.size() > (std::size_t)MAX_SKILLS) {
        return false;
    }
    out.clear();
    for (std::size_t i = 0; i < parts.size(); i += 1) {
        if (!isWord(parts[i], 16)) {
            return false;
        }
        bool seen = false;
        for (std::size_t j = 0; j < out.size(); j += 1) {
            if (out[j] == parts[i]) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            out.push_back(parts[i]);
        }
    }
    return true;
}

bool inRange(long long value, int low, int high) {
    return value >= (long long)low && value <= (long long)high;
}
