#include "app.hpp"

using namespace std;

namespace {

const string UID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";
const string NAME_CHARS = UID_CHARS + ".-";
const char *CHRONO_NAMES[3] = {"early", "neutral", "night"};
const char *FIELD_NAMES[6] = {"bed", "wake", "quality", "caffeine", "exercise", "date"};
const char *SORT_NAMES[4] = {"date", "dur", "quality", "score"};
const char *ORDER_NAMES[2] = {"asc", "desc"};

bool validChars(const string &text, const string &allowed, size_t low, size_t high) {
    if (text.size() < low || text.size() > high) {
        return false;
    }
    size_t index = 0;
    while (index < text.size()) {
        if (allowed.find(text[index]) == string::npos) {
            return false;
        }
        index += 1;
    }
    return true;
}

bool lookupName(const string &text, const char *const *names, int count, int &out) {
    for (int index = 0; index < count; index += 1) {
        if (text == names[index]) {
            out = index;
            return true;
        }
    }
    return false;
}

} // namespace

vector<string> tokenize(const string &line) {
    vector<string> toks;
    string current;
    for (size_t index = 0; index < line.size(); index += 1) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
            if (!current.empty()) {
                toks.push_back(current);
                current.clear();
            }
            continue;
        }
        current.push_back(ch);
    }
    if (!current.empty()) {
        toks.push_back(current);
    }
    return toks;
}

bool parseInt(const string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
        if (text.size() == 1) {
            return false;
        }
    }
    long long value = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000) {
            return false;
        }
        index += 1;
    }
    value *= sign;
    if (value < -100000 || value > 100000) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parseUid(const string &text, string &out) {
    if (!validChars(text, UID_CHARS, 1, 16)) {
        return false;
    }
    out = text;
    return true;
}

bool parseName(const string &text, string &out) {
    if (!validChars(text, NAME_CHARS, 1, 24)) {
        return false;
    }
    out = text;
    return true;
}

bool parseDate(const string &text, string &out) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') {
        return false;
    }
    int year = 0;
    int month = 0;
    int day = 0;
    if (!parseInt(text.substr(0, 4), year) || !parseInt(text.substr(5, 2), month) ||
        !parseInt(text.substr(8, 2), day)) {
        return false;
    }
    if (year < 1900 || year > 2100) {
        return false;
    }
    if (month < 1 || month > 12) {
        return false;
    }
    if (day < 1 || day > 31) {
        return false;
    }
    out = text;
    return true;
}

bool parseChrono(const string &text, int &out) {
    return lookupName(text, CHRONO_NAMES, 3, out);
}

bool parseField(const string &text, int &out) {
    int index = 0;
    if (!lookupName(text, FIELD_NAMES, 6, index)) {
        return false;
    }
    out = index + 1;
    return true;
}

bool parseSort(const string &text, int &out) {
    return lookupName(text, SORT_NAMES, 4, out);
}

bool parseOrder(const string &text, int &out) {
    return lookupName(text, ORDER_NAMES, 2, out);
}

int clampValue(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
