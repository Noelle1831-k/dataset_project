#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (char ch : line) {
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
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

bool valid_id(const std::string &text) {
    if (text.empty() || static_cast<int>(text.size()) > MAX_ID) {
        return false;
    }
    for (char ch : text) {
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool parse_ll(const std::string &text, long long low, long long high, long long &out) {
    if (text.empty() || text.size() > 18) {
        return false;
    }
    std::size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    for (std::size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    long long value = 0;
    try {
        value = std::stoll(text);
    } catch (...) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

std::string normalize_mode(const std::string &text) {
    std::string upper = text;
    for (char &ch : upper) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    if (upper == "ALL") {
        return "ALL";
    }
    if (upper == "PUBLIC" || upper == "RIDESHARE" || upper == "TAXI") {
        return upper;
    }
    return "";
}

long long parse_limit(const std::string &text) {
    long long value = 0;
    if (!parse_ll(text, 1, MAX_LIMIT, value)) {
        return -1;
    }
    return value;
}

CompareArgs split_compare(const std::vector<std::string> &tokens) {
    CompareArgs args;
    if (tokens.size() > 1) {
        args.trip_id = tokens[1];
    }
    if (tokens.size() == 3) {
        char first = tokens[2][0];
        if ((first >= '0' && first <= '9') || first == '-' || first == '+') {
            long long value = parse_limit(tokens[2]);
            if (value < 0) {
                args.error = "LIMIT";
                return args;
            }
            args.limit = static_cast<int>(value);
        } else {
            args.mode = normalize_mode(tokens[2]);
            if (args.mode.empty()) {
                args.error = "MODE";
                return args;
            }
        }
    } else if (tokens.size() == 4) {
        args.mode = normalize_mode(tokens[2]);
        if (args.mode.empty()) {
            args.error = "MODE";
            return args;
        }
        long long value = parse_limit(tokens[3]);
        if (value < 0) {
            args.error = "LIMIT";
            return args;
        }
        args.limit = static_cast<int>(value);
    } else if (tokens.size() > 4) {
        args.error = "ARGS";
    }
    return args;
}
