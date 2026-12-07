#include "app.hpp"

const char *CATEGORY_NAMES[5] = {"adventure", "culture", "cuisine", "wellness", "nature"};
static const char *FIELD_NAMES[7] = {"name", "category", "locality", "duration",
                                     "cost", "seats", "rating"};

std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream iss(line);
    std::vector<std::string> tokens;
    std::string tok;
    while (iss >> tok) {
        tokens.push_back(tok);
    }
    return tokens;
}

bool parse_int(const std::string &tok, long long lo, long long hi, long long &out) {
    if (tok.empty()) {
        return false;
    }
    std::size_t i = 0;
    bool negative = false;
    if (tok[0] == '+' || tok[0] == '-') {
        negative = tok[0] == '-';
        i = 1;
    }
    if (i >= tok.size()) {
        return false;
    }
    long long value = 0;
    for (; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            return false;
        }
    }
    if (negative) {
        value = -value;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = value;
    return true;
}

bool valid_token(const std::string &tok) {
    if (tok.size() < 1 || tok.size() > 24) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        unsigned char ch = static_cast<unsigned char>(tok[i]);
        if (!(std::isalnum(ch) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool valid_category(const std::string &tok) {
    return category_index(tok) >= 0;
}

bool valid_field(const std::string &tok) {
    for (int i = 0; i < 7; i += 1) {
        if (tok == FIELD_NAMES[i]) {
            return true;
        }
    }
    return false;
}

int category_index(const std::string &tok) {
    for (int i = 0; i < 5; i += 1) {
        if (tok == CATEGORY_NAMES[i]) {
            return i;
        }
    }
    return -1;
}
