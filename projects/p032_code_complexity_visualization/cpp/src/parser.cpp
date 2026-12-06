#include "app.hpp"

#include <cctype>
#include <climits>
#include <string>
#include <vector>

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    int index = 0;
    while (index < static_cast<int>(line.size())) {
        while (index < static_cast<int>(line.size()) && isspace(line[index])) {
            index += 1;
        }
        int start = index;
        while (index < static_cast<int>(line.size()) && !isspace(line[index])) {
            index += 1;
        }
        if (index > start) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

string upper_copy(const string &text) {
    string result = text;
    for (char &character : result) {
        character = static_cast<char>(toupper(character));
    }
    return result;
}

bool parse_int(const string &text, long long &value) {
    int index = 0;
    if (text.empty()) {
        return false;
    }
    if (text[0] == '+' || text[0] == '-') {
        if (text.size() == 1) {
            return false;
        }
        index = 1;
    }
    for (int cursor = index; cursor < static_cast<int>(text.size()); cursor += 1) {
        if (!isdigit(text[cursor])) {
            return false;
        }
    }
    try {
        value = stoll(text);
    } catch (...) {
        return false;
    }
    return value >= INT_MIN && value <= INT_MAX;
}

bool valid_name(const string &name) {
    if (name.empty() || name.size() > 32) {
        return false;
    }
    for (char character : name) {
        if (!isalnum(character) && character != '_' && character != ':' &&
            character != '.' && character != '/' && character != '-') {
            return false;
        }
    }
    return true;
}

int parse_metrics(const vector<string> &tokens, int start,
                  int &loc, int &cc, int &dup) {
    if (start + 3 > static_cast<int>(tokens.size())) {
        return 0;
    }
    long long a = 0;
    long long b = 0;
    long long c = 0;
    if (!parse_int(tokens[start], a) || !parse_int(tokens[start + 1], b) ||
        !parse_int(tokens[start + 2], c)) {
        return 0;
    }
    if (a < 1 || a > 1000000 || b < 1 || b > 1000000 || c < 0 || c > 10000) {
        return -1;
    }
    loc = static_cast<int>(a);
    cc = static_cast<int>(b);
    dup = static_cast<int>(c);
    return 1;
}
