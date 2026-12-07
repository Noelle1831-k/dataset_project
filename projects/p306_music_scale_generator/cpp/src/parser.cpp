#include "app.hpp"

using namespace std;

const char *NOTE_NAMES[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};

vector<string> split_tokens(const string &line) {
    vector<string> tokens;
    string current;
    for (size_t index = 0; index < line.size(); index += 1) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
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

bool parse_int(const string &token, long long &out) {
    if (token.empty()) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (token[0] == '-') {
        sign = -1;
        index = 1;
    } else if (token[0] == '+') {
        index = 1;
    }
    if (index >= token.size()) {
        return false;
    }
    if (static_cast<int>(token.size() - index) > kIntMaxDigits) {
        return false;
    }
    long long value = 0;
    while (index < token.size()) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<long long>(ch - '0');
        index += 1;
    }
    out = static_cast<long long>(sign) * value;
    return true;
}

bool valid_id(const string &token) {
    if (token.empty()) {
        return false;
    }
    if (static_cast<int>(token.size()) < kIdMinLen || static_cast<int>(token.size()) > kIdMaxLen) {
        return false;
    }
    char first = token[0];
    if (first < 'a' || first > 'z') {
        return false;
    }
    for (size_t index = 1; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool parse_pattern(const string &token, vector<int> &out) {
    out.clear();
    if (token.empty()) {
        return false;
    }
    vector<string> parts;
    string current;
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch == ',') {
            parts.push_back(current);
            current.clear();
        } else {
            current.push_back(ch);
        }
    }
    parts.push_back(current);
    if (static_cast<int>(parts.size()) > kPatternMaxDegrees) {
        return false;
    }
    vector<int> values;
    for (size_t index = 0; index < parts.size(); index += 1) {
        long long value = 0;
        if (!parse_int(parts[index], value)) {
            return false;
        }
        if (value < kOffsetMin || value > kOffsetMax) {
            return false;
        }
        values.push_back(static_cast<int>(value));
    }
    if (values[0] != kOffsetMin) {
        return false;
    }
    int previous = kOffsetMin - 1;
    for (size_t index = 0; index < values.size(); index += 1) {
        if (values[index] <= previous) {
            return false;
        }
        previous = values[index];
    }
    out = values;
    return true;
}

string note_name(int midi) {
    int pitch = midi % 12;
    int octave = midi / 12 - 1;
    return string(NOTE_NAMES[pitch]) + to_string(octave);
}
