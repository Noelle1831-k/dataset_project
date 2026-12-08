#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

string trimText(const string &line) {
    size_t start = 0;
    while (start < line.size() && isspace(static_cast<unsigned char>(line[start]))) {
        start += 1;
    }
    size_t end = line.size();
    while (end > start && isspace(static_cast<unsigned char>(line[end - 1]))) {
        end -= 1;
    }
    return line.substr(start, end - start);
}

bool allowedNameChar(char ch) {
    return isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-'
        || ch == '.' || ch == ':';
}

bool allowedLabelChar(char ch) {
    return allowedNameChar(ch) || ch == '/' || ch == '+';
}

int arityLow(const string &command) {
    if (command == "REGISTER") { return 3; }
    if (command == "APPEND") { return 4; }
    if (command == "REPORT" || command == "ROLLBACK") { return 2; }
    if (command == "REMOVE" || command == "TREND" || command == "RANK") { return 2; }
    return 1;
}

int arityHigh(const string &command) {
    if (command == "REMOVE" || command == "TREND" || command == "RANK") { return 3; }
    if (command == "REGISTER") { return 3; }
    if (command == "APPEND") { return 4; }
    if (command == "REPORT" || command == "ROLLBACK") { return 2; }
    return 1;
}

bool knownCommand(const string &command) {
    return command == "REGISTER" || command == "APPEND" || command == "REMOVE"
        || command == "TREND" || command == "RANK" || command == "REPORT"
        || command == "ROLLBACK" || command == "EXIT" || command == "QUIT";
}

}  // namespace

Tokens engine::splitLine(const string &line) {
    Tokens result;
    string text = trimText(line);
    if (text.empty()) {
        result.empty = true;
        return result;
    }
    size_t position = 0;
    while (position < text.size()) {
        while (position < text.size()
               && isspace(static_cast<unsigned char>(text[position]))) {
            position += 1;
        }
        if (position >= text.size()) { break; }
        size_t start = position;
        while (position < text.size()
               && !isspace(static_cast<unsigned char>(text[position]))) {
            position += 1;
        }
        result.words.push_back(text.substr(start, position - start));
    }
    if (result.words.size() > 8) {
        result.valid = false;
        return result;
    }
    for (size_t index = 0; index < result.words[0].size(); index += 1) {
        result.words[0][index] = static_cast<char>(
            toupper(static_cast<unsigned char>(result.words[0][index])));
    }
    return result;
}

bool engine::parseI64(const string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) { return false; }
    size_t position = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        position = 1;
    }
    if (position >= text.size()) { return false; }
    if (text.size() > position + 1 && text[position] == '0') { return false; }
    if (negative && text == "-0") { return false; }
    i64 value = 0;
    for (; position < text.size(); position += 1) {
        char ch = text[position];
        if (ch < '0' || ch > '9') { return false; }
        i64 digit = static_cast<i64>(ch - '0');
        if (value > (high + 9) / 10) { return false; }
        value = value * 10 + digit;
        if (value > high && !negative) { return false; }
    }
    if (negative) { value = -value; }
    if (value < low || value > high) { return false; }
    out = value;
    return true;
}

bool engine::validName(const string &text) {
    if (text.empty() || text.size() > 32) { return false; }
    for (char ch : text) {
        if (!allowedNameChar(ch)) { return false; }
    }
    return true;
}

bool engine::validLabel(const string &text) {
    if (text.empty() || text.size() > 40) { return false; }
    for (char ch : text) {
        if (!allowedLabelChar(ch)) { return false; }
    }
    return true;
}

string engine::shapeError(const vector<string> &words) {
    if (words.empty()) { return ""; }
    if (!knownCommand(words[0])) { return "ERR CMD"; }
    int low = arityLow(words[0]);
    int high = arityHigh(words[0]);
    int count = static_cast<int>(words.size());
    if (count < low || count > high) { return "ERR SYNTAX"; }
    return "";
}
