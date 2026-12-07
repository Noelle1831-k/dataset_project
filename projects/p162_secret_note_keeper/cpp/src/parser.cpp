#include "app.hpp"

int splitTokens(const std::string &line, std::vector<std::string> &out) {
    out.clear();
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                out.push_back(current);
                current.clear();
            }
            continue;
        }
        current.push_back(ch);
    }
    if (!current.empty()) {
        out.push_back(current);
    }
    if ((int)out.size() > MAX_TOKENS) {
        return -1;
    }
    return (int)out.size();
}

bool validId(const std::string &tok) {
    if (tok.empty() || (int)tok.size() > MAX_ID) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); ++i) {
        char ch = tok[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (lower || upper || digit || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool validText(const std::string &tok) {
    if (tok.empty() || (int)tok.size() > MAX_BODY) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); ++i) {
        unsigned char ch = (unsigned char)tok[i];
        if (ch < 33 || ch > 126) {
            return false;
        }
    }
    return true;
}

bool parseBounded(const std::string &tok, int lo, int hi, int &value) {
    if (tok.empty() || (int)tok.size() > 10) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (tok[0] == '-') {
        negative = true;
        start = 1;
    } else if (tok[0] == '+') {
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    int digits = 0;
    long long acc = 0;
    for (std::size_t i = start; i < tok.size(); ++i) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (digits >= 9) {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        digits += 1;
    }
    if (negative) {
        acc = -acc;
    }
    if (acc < (long long)lo || acc > (long long)hi) {
        return false;
    }
    value = (int)acc;
    return true;
}

bool parsePrio(const std::string &tok, int &value) {
    return parseBounded(tok, 1, 5, value);
}

bool parseRank(const std::string &tok, int &value) {
    return parseBounded(tok, 1, 100, value);
}

std::string lowerAscii(const std::string &text) {
    std::string out;
    out.reserve(text.size());
    for (std::size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        if (ch >= 'A' && ch <= 'Z') {
            out.push_back((char)(ch + 32));
        } else {
            out.push_back(ch);
        }
    }
    return out;
}

bool contains(const std::string &haystack, const std::string &needle) {
    std::string h = lowerAscii(haystack);
    std::string n = lowerAscii(needle);
    if (n.empty()) {
        return true;
    }
    if (n.size() > h.size()) {
        return false;
    }
    std::size_t limit = h.size() - n.size();
    std::size_t i = 0;
    while (i <= limit) {
        if (h.compare(i, n.size(), n) == 0) {
            return true;
        }
        i += 1;
    }
    return false;
}
