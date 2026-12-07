#include "app.hpp"

using namespace std;

static const char *DIGITS = "0123456789";
static const char *TOKEN_EXTRA = "_-";
static const int MAX_DIGITS = 12;

bool isDigitChar(char ch) {
    for (int i = 0; i < 10; i++) {
        if (ch == DIGITS[i]) {
            return true;
        }
    }
    return false;
}

bool parseIntStrict(const string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    int start = 0;
    if (text[0] == '-') {
        start = 1;
    }
    if (start >= (int)text.size()) {
        return false;
    }
    if ((int)text.size() - start > MAX_DIGITS) {
        return false;
    }
    long long acc = 0;
    int seen = 0;
    for (int i = start; i < (int)text.size(); i++) {
        if (!isDigitChar(text[i])) {
            return false;
        }
        acc = acc * 10 + (text[i] - '0');
        seen += 1;
    }
    if (seen == 0) {
        return false;
    }
    out = (start == 1) ? -acc : acc;
    return true;
}

bool isToken(const string &text) {
    if (text.empty() || (int)text.size() > 24) {
        return false;
    }
    for (int i = 0; i < (int)text.size(); i++) {
        char ch = text[i];
        if (isDigitChar(ch) || (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
            continue;
        }
        bool extra = false;
        for (int k = 0; k < 2; k++) {
            if (ch == TOKEN_EXTRA[k]) {
                extra = true;
            }
        }
        if (extra) {
            continue;
        }
        return false;
    }
    return true;
}

bool inRange(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

vector<string> tokenize(const string &line) {
    vector<string> out;
    string cur;
    for (int i = 0; i < (int)line.size(); i++) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r') {
            if (!cur.empty()) {
                out.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(ch);
        }
    }
    if (!cur.empty()) {
        out.push_back(cur);
    }
    return out;
}

void parseCommand(const string &line, string &cmd, vector<string> &args) {
    vector<string> parts = tokenize(line);
    cmd = "";
    args.clear();
    if (parts.empty()) {
        return;
    }
    cmd = parts[0];
    for (int i = 0; i < (int)cmd.size(); i++) {
        if (cmd[i] >= 'a' && cmd[i] <= 'z') {
            cmd[i] = (char)(cmd[i] - 32);
        }
    }
    for (int i = 1; i < (int)parts.size(); i++) {
        args.push_back(parts[i]);
    }
}

bool parseFields(const vector<string> &tokens, int count, vector<long long> &out) {
    if ((int)tokens.size() != count) {
        return false;
    }
    out.clear();
    for (int i = 0; i < count; i++) {
        long long num = 0;
        if (!parseIntStrict(tokens[i], num)) {
            return false;
        }
        out.push_back(num);
    }
    return true;
}

string lowerAscii(const string &text) {
    string out = text;
    for (int i = 0; i < (int)out.size(); i++) {
        if (out[i] >= 'A' && out[i] <= 'Z') {
            out[i] = (char)(out[i] + 32);
        }
    }
    return out;
}
