// Line tokenizer and strict scalar parsers for the CuisineConnect engine.

#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string buf;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!buf.empty()) {
                tokens.push_back(buf);
                buf.clear();
            }
        } else {
            buf.push_back(ch);
        }
    }
    if (!buf.empty()) {
        tokens.push_back(buf);
    }
    return tokens;
}

int parse_int(const std::string &tok) {
    if (tok.empty()) {
        throw CommandError{"SYNTAX"};
    }
    size_t start = 0;
    bool neg = false;
    if (tok[0] == '-' || tok[0] == '+') {
        neg = tok[0] == '-';
        start = 1;
    }
    if (start >= tok.size()) {
        throw CommandError{"SYNTAX"};
    }
    long long value = 0;
    for (size_t i = start; i < tok.size(); i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            throw CommandError{"SYNTAX"};
        }
        value = value * 10 + (tok[i] - '0');
        if (value > 4000000000LL) {
            throw CommandError{"ARG"};
        }
    }
    int result = static_cast<int>(value);
    if (neg) {
        result = -result;
    }
    return result;
}

int parse_bounded(const std::string &tok, int low, int high) {
    int value = parse_int(tok);
    if (value < low || value > high) {
        throw CommandError{"ARG"};
    }
    return value;
}

void parse_arity(const std::vector<std::string> &tokens, size_t count) {
    if (tokens.size() != count) {
        throw CommandError{"SYNTAX"};
    }
}

std::string parse_name(const std::string &tok) {
    if (tok.empty() || tok.size() > 24) {
        throw CommandError{"ARG"};
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        if (tok[i] < '!' || tok[i] > '~') {
            throw CommandError{"ARG"};
        }
    }
    return tok;
}

std::string parse_enum(const std::string &tok, const std::vector<std::string> &allowed) {
    for (size_t i = 0; i < allowed.size(); i += 1) {
        if (tok == allowed[i]) {
            return tok;
        }
    }
    throw CommandError{"ARG"};
}

std::pair<int, int> parse_pair(const std::string &tok) {
    int colons = 0;
    size_t split = 0;
    for (size_t i = 0; i < tok.size(); i += 1) {
        if (tok[i] == ':') {
            colons += 1;
            split = i;
        }
    }
    if (colons != 1) {
        throw CommandError{"SYNTAX"};
    }
    std::string left = tok.substr(0, split);
    std::string right = tok.substr(split + 1);
    int dish_id = parse_bounded(left, 1, 99999);
    int qty = parse_bounded(right, 1, 50);
    return std::pair<int, int>(dish_id, qty);
}

int parse_slot(const std::string &tok) {
    int value = parse_int(tok);
    if (value == -1) {
        return value;
    }
    if (value < 0 || value > 1425) {
        throw CommandError{"ARG"};
    }
    if (value % 15 != 0) {
        throw CommandError{"ARG"};
    }
    return value;
}

std::string parse_status_filter(const std::string &tok) {
    if (tok == "ALL") {
        return tok;
    }
    std::vector<std::string> allowed;
    allowed.push_back("NEW");
    allowed.push_back("CUSTOMIZED");
    allowed.push_back("SCHEDULED");
    allowed.push_back("CANCELED");
    return parse_enum(tok, allowed);
}
