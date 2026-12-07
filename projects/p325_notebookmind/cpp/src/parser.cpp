#include "app.hpp"

#include <cctype>

using namespace std;

void splitLine(const string &line, string &command, vector<string> &tokens) {
    tokens.clear();
    command.clear();
    size_t pos = 0;
    while (pos < line.size() && isspace(static_cast<unsigned char>(line[pos]))) {
        pos += 1;
    }
    if (pos >= line.size()) {
        return;
    }
    size_t start = pos;
    while (pos < line.size() && !isspace(static_cast<unsigned char>(line[pos]))) {
        pos += 1;
    }
    command = line.substr(start, pos - start);
    for (char &ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    while (pos < line.size()) {
        while (pos < line.size() && isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        start = pos;
        while (pos < line.size() && !isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        tokens.push_back(line.substr(start, pos - start));
    }
}

bool parseStrict(const string &text, int low, int high, int &value) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    if (text[0] == '+') {
        pos = 1;
    } else if (text[0] == '-') {
        return false;
    }
    if (pos >= text.size() || text.size() - pos > 6) {
        return false;
    }
    long long total = 0;
    for (size_t i = pos; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        total = total * 10 + (text[i] - '0');
    }
    if (total < low || total > high) {
        return false;
    }
    value = static_cast<int>(total);
    return true;
}

bool isToken(const string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (char ch : text) {
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool validKind(const string &text) {
    return text == "idea" || text == "map" || text == "flow" || text == "diagram";
}

bool argCount(const vector<string> &tokens, int expected) {
    return static_cast<int>(tokens.size()) == expected;
}

bool validateIdea(const string &page, const string &kind, const string &color,
                  const string &label, const string &weight) {
    int parsed = 0;
    if (!parseStrict(page, 1, 999, parsed)) {
        return false;
    }
    if (!validKind(kind) || !isToken(color) || !isToken(label)) {
        return false;
    }
    return parseStrict(weight, 1, 100, parsed);
}

bool validateField(const string &field, const string &value) {
    int parsed = 0;
    if (field == "page") {
        return parseStrict(value, 1, 999, parsed);
    }
    if (field == "kind") {
        return validKind(value);
    }
    if (field == "color" || field == "label") {
        return isToken(value);
    }
    if (field == "weight") {
        return parseStrict(value, 1, 100, parsed);
    }
    return false;
}
