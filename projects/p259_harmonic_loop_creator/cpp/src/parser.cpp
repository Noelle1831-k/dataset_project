#include "app.hpp"

#include <cstdlib>

using namespace std;

const vector<string> ROOTS = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};

const map<string, vector<int>> QUALITIES = {
    {"maj", {0, 4, 7}},
    {"min", {0, 3, 7}},
    {"dom7", {0, 4, 7, 10}},
    {"maj7", {0, 4, 7, 11}},
    {"min7", {0, 3, 7, 10}},
    {"sus2", {0, 2, 7}},
    {"sus4", {0, 5, 7}},
    {"dim", {0, 3, 6}},
    {"aug", {0, 4, 8}},
};

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace((unsigned char)line[index])) {
            index += 1;
        }
        size_t start = index;
        while (index < line.size() && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (index > start) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

bool parseInteger(const string &token, int low, int high, int &out) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    for (size_t index = start; index < token.size(); index += 1) {
        if (token[index] < '0' || token[index] > '9') {
            return false;
        }
    }
    long value = strtol(token.c_str(), nullptr, 10);
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool validId(const string &token) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    for (char ch : token) {
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parseRoot(const string &token, int &out) {
    for (size_t index = 0; index < ROOTS.size(); index += 1) {
        string upper = token;
        for (char &ch : upper) {
            ch = static_cast<char>(toupper((unsigned char)ch));
        }
        if (ROOTS[index] == upper) {
            out = static_cast<int>(index);
            return true;
        }
    }
    return false;
}

bool parseQuality(const string &token, string &out) {
    string lower = token;
    for (char &ch : lower) {
        ch = static_cast<char>(tolower((unsigned char)ch));
    }
    if (QUALITIES.find(lower) == QUALITIES.end()) {
        return false;
    }
    out = lower;
    return true;
}

string noteName(int root, int shift) {
    return ROOTS[(root + shift) % 12];
}
