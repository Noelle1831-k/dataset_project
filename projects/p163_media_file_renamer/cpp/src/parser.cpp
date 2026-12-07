#include "app.hpp"

using namespace std;

const char *ID_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789._-";
const char *KINDS[3] = {"IMG", "VID", "AUD"};
const char *FIELDS[5] = {"name", "kind", "dur", "size", "date"};

vector<string> tokenize(const string &line) {
    vector<string> parts;
    string current;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                parts.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        parts.push_back(current);
    }
    return parts;
}

bool parseInt(const string &token, long long &out) {
    if (token.empty()) {
        return false;
    }
    size_t pos = 0;
    if (token[0] == '+' || token[0] == '-') {
        pos = 1;
    }
    if (pos >= token.size()) {
        return false;
    }
    while (pos < token.size()) {
        if (token[pos] < '0' || token[pos] > '9') {
            return false;
        }
        pos += 1;
    }
    out = atoll(token.c_str());
    return true;
}

long long readInt(const string &token, long long low, long long high) {
    long long value = 0;
    if (!parseInt(token, value)) {
        throw Reject{"ARG"};
    }
    if (value < low || value > high) {
        throw Reject{"RANGE"};
    }
    return value;
}

bool validWord(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        if (strchr(ID_CHARS, text[i]) == nullptr) {
            return false;
        }
    }
    return true;
}

bool validId(const string &text) {
    return validWord(text, ID_LIMIT);
}

bool validName(const string &text) {
    return validWord(text, NAME_LIMIT);
}

bool validKind(const string &text) {
    for (int i = 0; i < 3; ++i) {
        if (text == KINDS[i]) {
            return true;
        }
    }
    return false;
}

bool validField(const string &text) {
    for (int i = 0; i < 5; ++i) {
        if (text == FIELDS[i]) {
            return true;
        }
    }
    return false;
}

string decodeOptional(const string &text) {
    if (text == "-") {
        return string();
    }
    return text;
}

void requireArity(const vector<string> &args, size_t want) {
    if (args.size() != want) {
        throw Reject{"ARG"};
    }
}
