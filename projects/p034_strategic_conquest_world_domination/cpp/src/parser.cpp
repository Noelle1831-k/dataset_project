#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_int(const std::string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long result = 0;
    for (; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        result = result * 10 + (ch - '0');
        if (result > 1000000000LL) {
            return false;
        }
    }
    value = static_cast<int>(sign * result);
    return true;
}

bool arg_count(const std::vector<std::string> &tokens, size_t expected) {
    return tokens.size() == expected;
}

bool owner_exists(const std::string &name) {
    return name == "P1" || name == "A1" || name == "A2";
}

bool valid_limit(const std::string &text, int low, int high, int &value) {
    if (!parse_int(text, value)) {
        return false;
    }
    return value >= low && value <= high;
}

std::string csv_ids(const std::vector<int> &values) {
    std::string result;
    for (size_t index = 0; index < values.size(); ++index) {
        if (index > 0) {
            result += ",";
        }
        result += std::to_string(values[index]);
    }
    return result;
}
