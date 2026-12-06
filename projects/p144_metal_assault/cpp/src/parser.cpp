#include "app.hpp"

#include <sstream>

using namespace std;

namespace app {

vector<string> tokenize(const string &line) {
    istringstream iss(line);
    vector<string> tokens;
    string piece;
    while (iss >> piece) {
        tokens.push_back(piece);
    }
    return tokens;
}

string cmdName(const vector<string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    string name = tokens[0];
    for (int i = 0; i < (int)name.size(); i++) {
        char ch = name[i];
        if (ch >= 'a' && ch <= 'z') {
            name[i] = (char)(ch - 32);
        }
    }
    return name;
}

bool parseInt(const string &tok, int &out) {
    if (tok.empty()) {
        return false;
    }
    int i = 0;
    int sign = 1;
    if (tok[0] == '+' || tok[0] == '-') {
        if (tok[0] == '-') {
            sign = -1;
        }
        i = 1;
    }
    if (i >= (int)tok.size()) {
        return false;
    }
    int value = 0;
    int digits = 0;
    while (i < (int)tok.size()) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        digits += 1;
        if (digits > 9) {
            return false;
        }
        i += 1;
    }
    out = sign * value;
    return true;
}

bool argInt(const vector<string> &tokens, int idx, int &out) {
    if (idx < 0 || idx >= (int)tokens.size()) {
        return false;
    }
    return parseInt(tokens[idx], out);
}

bool inRange(int value, int low, int high) {
    return value >= low && value <= high;
}

bool hasArgs(const vector<string> &tokens, int count) {
    return (int)tokens.size() - 1 == count;
}

string err(const string &code) {
    return "ERR " + code;
}

}  // namespace app
