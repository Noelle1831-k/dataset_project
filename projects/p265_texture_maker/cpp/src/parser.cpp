#include "app.hpp"

bool is_blank(const string &line) {
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            return false;
        }
    }
    return true;
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && !isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        tokens.push_back(line.substr(start, i - start));
    }
    return tokens;
}

bool to_int(const string &tok, int &out) {
    if (tok.size() == 0) {
        return false;
    }
    size_t i = 0;
    int sign = 1;
    if (tok[0] == '-' || tok[0] == '+') {
        if (tok[0] == '-') {
            sign = -1;
        }
        i = 1;
        if (i >= tok.size()) {
            return false;
        }
    }
    int digits = 0;
    int value = 0;
    while (i < tok.size()) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        digits += 1;
        i += 1;
        if (value > 1000000000) {
            return false;
        }
    }
    if (digits == 0) {
        return false;
    }
    out = sign * value;
    return true;
}

bool int_arg(const vector<string> &args, size_t pos, int &out) {
    if (pos >= args.size()) {
        return false;
    }
    return to_int(args[pos], out);
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool valid_value(int value) {
    return in_range(value, 0, 255);
}

bool valid_coord(int value, int limit) {
    return in_range(value, 0, limit - 1);
}

bool valid_dim(int value) {
    return in_range(value, 1, kMaxDim);
}

string upper_copy(const string &text) {
    string result = text;
    for (size_t i = 0; i < result.size(); i += 1) {
        result[i] = static_cast<char>(toupper(static_cast<unsigned char>(result[i])));
    }
    return result;
}
