#include "app.hpp"
#include <cctype>
using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> toks;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && !isspace((unsigned char)line[i])) {
            i += 1;
        }
        toks.push_back(line.substr(start, i - start));
    }
    return toks;
}

bool isInt(const string &tok) {
    if (tok.size() == 0) {
        return false;
    }
    size_t start = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    for (size_t i = start; i < tok.size(); i += 1) {
        if (!isdigit((unsigned char)tok[i])) {
            return false;
        }
    }
    return true;
}

int parseInt10(const string &tok) {
    bool neg = false;
    size_t i = 0;
    if (tok[0] == '+') {
        i = 1;
    } else if (tok[0] == '-') {
        neg = true;
        i = 1;
    }
    long long value = 0;
    while (i < tok.size()) {
        value = value * 10 + (tok[i] - '0');
        i += 1;
    }
    if (neg) {
        value = -value;
    }
    return (int)value;
}

bool boundedInt(const string &tok, int lo, int hi, int &value) {
    if (!isInt(tok)) {
        return false;
    }
    int parsed = parseInt10(tok);
    if (parsed < lo || parsed > hi) {
        return false;
    }
    value = parsed;
    return true;
}

bool validId(const string &tok) {
    if (tok.size() == 0 || tok.size() > (size_t)MAX_ID_LEN) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool parseCmd(const string &line, Command &cmd) {
    vector<string> toks = tokenize(line);
    if (toks.size() == 0) {
        cmd.has = false;
        return false;
    }
    cmd.has = true;
    cmd.verb = toks[0];
    for (size_t i = 0; i < cmd.verb.size(); i += 1) {
        if (cmd.verb[i] >= 'a' && cmd.verb[i] <= 'z') {
            cmd.verb[i] = (char)(cmd.verb[i] - 'a' + 'A');
        }
    }
    cmd.args.clear();
    for (size_t i = 1; i < toks.size(); i += 1) {
        cmd.args.push_back(toks[i]);
    }
    return true;
}

bool argCount(const vector<string> &args, int expected) {
    return (int)args.size() == expected;
}
