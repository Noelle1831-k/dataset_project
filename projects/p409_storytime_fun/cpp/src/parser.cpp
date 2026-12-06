#include "app.hpp"

namespace {
struct WeightEntry {
    const char *name;
    long long weight;
};

const WeightEntry THEME_TABLE[] = {
    {"forest", 3}, {"ocean", 4}, {"space", 5}, {"castle", 6}, {"city", 2},
};

const WeightEntry CHAR_TABLE[] = {
    {"fox", 2}, {"bear", 3}, {"robot", 4}, {"fairy", 5}, {"dragon", 6},
};
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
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

bool parse_int(const std::string &tok, long long lo, long long hi, long long &out) {
    if (tok.empty()) {
        return false;
    }
    size_t start = 0;
    if (tok[0] == '-') {
        start = 1;
    } else if (tok[0] == '+') {
        return false;
    }
    if (start >= tok.size()) {
        return false;
    }
    for (size_t i = start; i < tok.size(); ++i) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    size_t first = start;
    while (first < tok.size() && tok[first] == '0') {
        ++first;
    }
    if (tok.size() - first > 9) {
        return false;
    }
    long long value = 0;
    for (size_t i = first; i < tok.size(); ++i) {
        value = value * 10 + (tok[i] - '0');
    }
    if (start == 1 && value != 0) {
        value = -value;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = value;
    return true;
}

bool valid_id(const std::string &tok) {
    if (tok.empty() || tok.size() > 12) {
        return false;
    }
    if (tok[0] < 'a' || tok[0] > 'z') {
        return false;
    }
    for (size_t i = 0; i < tok.size(); ++i) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool valid_title(const std::string &tok) {
    if (tok.empty() || tok.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); ++i) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool theme_weight(const std::string &theme, long long &weight) {
    for (size_t i = 0; i < sizeof(THEME_TABLE) / sizeof(THEME_TABLE[0]); ++i) {
        if (theme == THEME_TABLE[i].name) {
            weight = THEME_TABLE[i].weight;
            return true;
        }
    }
    return false;
}

bool char_weight(const std::string &character, long long &weight) {
    for (size_t i = 0; i < sizeof(CHAR_TABLE) / sizeof(CHAR_TABLE[0]); ++i) {
        if (character == CHAR_TABLE[i].name) {
            weight = CHAR_TABLE[i].weight;
            return true;
        }
    }
    return false;
}

bool valid_theme(const std::string &tok) {
    long long weight = 0;
    return theme_weight(tok, weight);
}

bool valid_character(const std::string &tok) {
    long long weight = 0;
    return char_weight(tok, weight);
}
