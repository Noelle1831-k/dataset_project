#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> toks;
    string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
            if (!current.empty()) {
                toks.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        toks.push_back(current);
    }
    return toks;
}

ParseResult parseInteger(const string &text, int low, int high) {
    ParseResult result;
    result.ok = false;
    result.value = 0;
    if (text.empty()) {
        return result;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start >= text.size()) {
        return result;
    }
    for (size_t i = start; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return result;
        }
    }
    long long acc = 0;
    bool overflow = false;
    for (size_t i = start; i < text.size(); i += 1) {
        acc = acc * 10 + (text[i] - '0');
        if (acc > 1000000000LL) {
            overflow = true;
            break;
        }
    }
    if (overflow) {
        return result;
    }
    if (text[0] == '-') {
        acc = -acc;
    }
    if (acc < low || acc > high) {
        return result;
    }
    result.ok = true;
    result.value = (int)acc;
    return result;
}

ParseResult parseId(const string &text) {
    return parseInteger(text, 1, 99999);
}

WordResult parseTeam(const string &text) {
    WordResult result;
    result.value = upperWord(text);
    result.ok = result.value == "RED" || result.value == "BLUE";
    return result;
}

WordResult parseMode(const string &text) {
    WordResult result;
    result.value = upperWord(text);
    result.ok = result.value == "TDM" || result.value == "CTF";
    return result;
}

string upperWord(const string &text) {
    string out = text;
    for (size_t i = 0; i < out.size(); i += 1) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = (char)(out[i] - 32);
        }
    }
    return out;
}

string err(const string &code) {
    return "ERR " + code;
}
