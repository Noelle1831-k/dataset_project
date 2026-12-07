#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t index = 0; index < line.size(); index += 1) {
        char ch = line[index];
        int code = static_cast<int>(static_cast<unsigned char>(ch));
        if (code <= 32) {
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

bool parse_int(const string &token, int &value) {
    if (token.empty() || token.size() > static_cast<size_t>(INT_CHARS)) {
        return false;
    }
    int sign = 1;
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    long long acc = 0;
    for (size_t index = start; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > INT_LIMIT + 1) {
            return false;
        }
    }
    value = static_cast<int>(sign * acc);
    return true;
}

bool valid_id(const string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        bool underscore = ch == '_';
        if (!lower && !digit && !underscore) {
            return false;
        }
    }
    return true;
}

string failure(const Request &req) {
    return "ERR " + (req.error.empty() ? string("SYNTAX") : req.error);
}

bool Request::arity(size_t expected) {
    if (tokens.size() != expected) {
        error = "SYNTAX";
        return false;
    }
    return true;
}

string Request::ident(size_t index) {
    if (index >= tokens.size() || !valid_id(tokens[index])) {
        error = "SYNTAX";
        return "";
    }
    return tokens[index];
}

bool Request::integer(size_t index, int &value) {
    if (index >= tokens.size() || !parse_int(tokens[index], value)) {
        error = "SYNTAX";
        return false;
    }
    return true;
}

bool Request::ranged(size_t index, int low, int high, int &value) {
    if (!integer(index, value)) {
        return false;
    }
    if (value < low || value > high) {
        error = "DOMAIN";
        return false;
    }
    return true;
}
