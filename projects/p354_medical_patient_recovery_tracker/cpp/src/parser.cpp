#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::string current;
    for (size_t i = 0; i < line.size(); i++) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                parts.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        parts.push_back(current);
    }
    return parts;
}

bool is_int_text(const std::string &text) {
    if (text.empty()) {
        return false;
    }
    size_t i = 0;
    if (text[0] == '-' || text[0] == '+') {
        i = 1;
        if (text.size() == 1) {
            return false;
        }
    }
    while (i < text.size()) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        i++;
    }
    return true;
}

bool to_int(const std::string &text, long long &value) {
    if (!is_int_text(text)) {
        return false;
    }
    long long sign = 1;
    size_t i = 0;
    if (text[0] == '-') {
        sign = -1;
        i = 1;
    } else if (text[0] == '+') {
        i = 1;
    }
    long long acc = 0;
    while (i < text.size()) {
        acc = acc * 10 + (text[i] - '0');
        i++;
    }
    value = sign * acc;
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool valid_plan(const std::string &token) {
    return token == "cardiac" || token == "ortho"
        || token == "neuro" || token == "resp";
}

bool valid_kind(const std::string &token) {
    return token == "adh" || token == "phy" || token == "fol";
}

bool valid_op(const std::string &token) {
    return token == "lt" || token == "le" || token == "eq"
        || token == "ge" || token == "gt";
}

bool valid_num_field(const std::string &token) {
    return token == "age" || token == "adh" || token == "phy"
        || token == "fol" || token == "score";
}

bool valid_text_field(const std::string &token) {
    return token == "name" || token == "plan";
}

bool compare_values(long long left, const std::string &op, long long right) {
    if (op == "lt") {
        return left < right;
    }
    if (op == "le") {
        return left <= right;
    }
    if (op == "eq") {
        return left == right;
    }
    if (op == "ge") {
        return left >= right;
    }
    return left > right;
}
