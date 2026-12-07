#include "app.hpp"

using namespace std;

vector<string> split_line(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_int(const string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index == token.size()) {
        return false;
    }
    long long parsed = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 2147483647LL) {
            return false;
        }
        index += 1;
    }
    value = static_cast<int>(parsed) * sign;
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool valid_id(const string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_')) {
            return false;
        }
    }
    return true;
}

void emit_err(const char *code) {
    printf("ERR %s\n", code);
}
