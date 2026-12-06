#include "app.hpp"

bool tokenize_line(const string &raw, vector<string> &tokens) {
    tokens.clear();
    istringstream stream(raw);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return !tokens.empty();
}

bool parse_int_token(const string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    char *end = nullptr;
    long parsed = strtol(token.c_str(), &end, 10);
    if (end == token.c_str() || *end != '\0') {
        return false;
    }
    if (parsed < -2147483647L || parsed > 2147483647L) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parse_numbers(const vector<string> &tokens, size_t count, vector<int> &values) {
    values.clear();
    if (tokens.size() != count + 1) {
        return false;
    }
    for (size_t i = 1; i <= count; i += 1) {
        int value = 0;
        if (!parse_int_token(tokens[i], value)) {
            return false;
        }
        values.push_back(value);
    }
    return true;
}

bool has_args(const vector<string> &tokens, size_t count) {
    return tokens.size() == count + 1;
}

bool is_color(int value) {
    return value >= 1 && value <= 9;
}

string to_upper(const string &text) {
    string result = text;
    for (size_t i = 0; i < result.size(); i += 1) {
        result[i] = static_cast<char>(toupper(static_cast<unsigned char>(result[i])));
    }
    return result;
}

string fail_code(const string &code) {
    return "ERR " + code;
}
