#include "app.hpp"

using namespace std;

vector<string> tokenize_line(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size()) {
            char ch = line[index];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                break;
            }
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size()) {
            char ch = line[index];
            if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
                break;
            }
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parse_int(const string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        if (text.size() == 1) {
            return false;
        }
        start = 1;
        negative = true;
    } else if (text[0] == '+') {
        return false;
    }
    long long parsed = 0;
    for (size_t index = start; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        int digit = ch - '0';
        if (parsed > (9223372036854775807LL - digit) / 10) {
            return false;
        }
        parsed = parsed * 10 + digit;
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool valid_name(const string &name) {
    if (name.empty() || name.size() > 16) {
        return false;
    }
    char first = name[0];
    if (!((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z'))) {
        return false;
    }
    for (size_t index = 1; index < name.size(); index += 1) {
        char ch = name[index];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parse_classes(const string &text, int &mask) {
    if (text.empty()) {
        return false;
    }
    mask = 0;
    for (size_t index = 0; index < text.size(); index += 1) {
        int bit = 0;
        char ch = text[index];
        if (ch == 'u') {
            bit = 1;
        } else if (ch == 'l') {
            bit = 2;
        } else if (ch == 'd') {
            bit = 4;
        } else if (ch == 's') {
            bit = 8;
        } else {
            return false;
        }
        if ((mask & bit) != 0) {
            return false;
        }
        mask |= bit;
    }
    return true;
}

string classes_text(int mask) {
    string text = "";
    if ((mask & 1) != 0) {
        text += "u";
    }
    if ((mask & 2) != 0) {
        text += "l";
    }
    if ((mask & 4) != 0) {
        text += "d";
    }
    if ((mask & 8) != 0) {
        text += "s";
    }
    return text;
}

bool parse_flag(const string &text, int &flag) {
    if (text == "0") {
        flag = 0;
        return true;
    }
    if (text == "1") {
        flag = 1;
        return true;
    }
    return false;
}

bool valid_password(const string &text) {
    if (text.empty() || text.size() > 128) {
        return false;
    }
    for (size_t index = 0; index < text.size(); index += 1) {
        int code = static_cast<int>(text[index]);
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}
