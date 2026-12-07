#include "app.hpp"

void splitTokens(const string &line, vector<string> &tokens) {
    tokens.clear();
    string current = "";
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current = "";
            }
        } else {
            current += ch;
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
}

bool parseInteger(const string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    int sign = 1;
    if (text[pos] == '-') {
        sign = -1;
        pos += 1;
    } else if (text[pos] == '+') {
        pos += 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    long long acc = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > INT_CAP) {
            return false;
        }
        pos += 1;
    }
    value = (int)(sign * acc);
    return true;
}

bool arityOk(const vector<string> &args, int expected) {
    if ((int)args.size() != expected) {
        return false;
    }
    for (size_t i = 0; i < args.size(); ++i) {
        if (args[i].empty()) {
            return false;
        }
    }
    return true;
}

bool parseCommand(const vector<string> &tokens, string &name, vector<string> &args) {
    args.clear();
    if (tokens.empty()) {
        return false;
    }
    name = tokens[0];
    for (size_t i = 0; i < name.size(); ++i) {
        if (name[i] >= 'a' && name[i] <= 'z') {
            name[i] = (char)(name[i] - 'a' + 'A');
        }
    }
    if (name.empty()) {
        return false;
    }
    for (size_t i = 1; i < tokens.size(); ++i) {
        args.push_back(tokens[i]);
    }
    return true;
}

bool itemIndex(const string &text, int &slot) {
    string upper = text;
    for (size_t i = 0; i < upper.size(); ++i) {
        if (upper[i] >= 'a' && upper[i] <= 'z') {
            upper[i] = (char)(upper[i] - 'a' + 'A');
        }
    }
    const char *names[ITEM_COUNT] = {"HEAL", "BLADE", "WARD"};
    for (int i = 0; i < ITEM_COUNT; ++i) {
        if (upper == names[i]) {
            slot = i;
            return true;
        }
    }
    return false;
}

string itemName(int slot) {
    const char *names[ITEM_COUNT] = {"HEAL", "BLADE", "WARD"};
    if (slot < 0 || slot >= ITEM_COUNT) {
        return "NONE";
    }
    return string(names[slot]);
}
