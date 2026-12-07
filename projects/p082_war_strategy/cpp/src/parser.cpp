#include "app.hpp"
using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        if (line[index] == ' ' || line[index] == '\t' || line[index] == '\r' || line[index] == '\n') {
            index += 1;
            continue;
        }
        size_t start = index;
        while (index < line.size() && line[index] != ' ' && line[index] != '\t' && line[index] != '\r' && line[index] != '\n') {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parse_int_strict(const string &token, int &out) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    for (size_t index = start; index < token.size(); index += 1) {
        if (token[index] < '0' || token[index] > '9') {
            return false;
        }
    }
    if (token.size() - start > 10) {
        return false;
    }
    long long value = 0;
    for (size_t index = start; index < token.size(); index += 1) {
        value = value * 10 + (token[index] - '0');
        if (value > 1000000000LL) {
            return false;
        }
    }
    out = (int)value;
    if (token[0] == '-') {
        out = -out;
    }
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool arg_numbers(const vector<string> &tokens, int count, vector<int> &out, string &code) {
    if ((int)tokens.size() != count + 1) {
        code = "BAD_ARGC";
        return false;
    }
    out.clear();
    for (int index = 1; index <= count; index += 1) {
        int value = 0;
        if (!parse_int_strict(tokens[index], value)) {
            code = "BAD_INT";
            return false;
        }
        out.push_back(value);
    }
    return true;
}

string error_line(const string &code) {
    return "ERR " + code;
}

string ok_line(const string &text) {
    return "OK " + text;
}
