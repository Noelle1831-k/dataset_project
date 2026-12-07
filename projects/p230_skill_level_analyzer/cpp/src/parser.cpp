#include "app.hpp"

#include <cctype>
#include <cstdlib>

using namespace std;

string trim_line(const string &line) {
    size_t first = 0;
    while (first < line.size() && isspace(static_cast<unsigned char>(line[first]))) {
        first += 1;
    }
    size_t last = line.size();
    while (last > first && isspace(static_cast<unsigned char>(line[last - 1]))) {
        last -= 1;
    }
    return line.substr(first, last - first);
}

vector<string> split_line(const string &line) {
    vector<string> tokens;
    string compact = trim_line(line);
    if (compact.empty()) {
        return tokens;
    }
    size_t index = 0;
    while (index < compact.size()) {
        while (index < compact.size() && isspace(static_cast<unsigned char>(compact[index]))) {
            index += 1;
        }
        if (index >= compact.size()) {
            break;
        }
        size_t start = index;
        while (index < compact.size() && !isspace(static_cast<unsigned char>(compact[index]))) {
            index += 1;
        }
        tokens.push_back(compact.substr(start, index - start));
    }
    return tokens;
}

int parse_integer(const string &text) {
    if (text.empty()) {
        throw CommandError{"ERR ARG"};
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index >= text.size()) {
        throw CommandError{"ERR ARG"};
    }
    long long value = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            throw CommandError{"ERR ARG"};
        }
        value = value * 10 + static_cast<long long>(ch - '0');
        if (value > static_cast<long long>(MAX_ID)) {
            throw CommandError{"ERR RANGE"};
        }
        index += 1;
    }
    value *= sign;
    if (value < -MAX_ID || value > MAX_ID) {
        throw CommandError{"ERR RANGE"};
    }
    return static_cast<int>(value);
}

int parse_positive(const string &text) {
    int value = parse_integer(text);
    if (value <= 0 || value > MAX_ID) {
        throw CommandError{"ERR ARG"};
    }
    return value;
}

int parse_bounded(const string &text, int low, int high) {
    int value = parse_integer(text);
    if (value < low || value > high) {
        throw CommandError{"ERR RANGE"};
    }
    return value;
}

string parse_name(const string &text) {
    if (text.empty() || static_cast<int>(text.size()) > MAX_NAME) {
        throw CommandError{"ERR ARG"};
    }
    return text;
}

string parse_tier(const string &text) {
    string upper;
    for (char ch : text) {
        upper.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    if (upper == "ALL" || upper == "NOVICE" || upper == "INTERMEDIATE" || upper == "ADVANCED" || upper == "EXPERT" || upper == "MASTER") {
        return upper;
    }
    throw CommandError{"ERR ARG"};
}

string tier_name(int index) {
    const char *names[5] = {"NOVICE", "INTERMEDIATE", "ADVANCED", "EXPERT", "MASTER"};
    if (index < 0 || index >= 5) {
        return names[0];
    }
    return names[index];
}

void require_count(const vector<string> &tokens, size_t expected) {
    if (tokens.size() != expected) {
        throw CommandError{"ERR SYNTAX"};
    }
}
