#include "app.hpp"

#include <cctype>
#include <string>
#include <vector>

using namespace std;

static bool is_known_command(const string &name) {
    const char *known[] = {"INIT", "MOVE", "UNDO", "STATE", "MAP", "RANK", "STATS", "QUIT"};
    for (int index = 0; index < 8; ++index) {
        if (name == known[index]) {
            return true;
        }
    }
    return false;
}

static int expected_arity(const string &name) {
    if (name == "INIT" || name == "MOVE" || name == "RANK") {
        return 1;
    }
    if (name == "MAP") {
        return 4;
    }
    return 0;
}

vector<string> split_line(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
        ++index;
    }
    while (index < line.size()) {
        size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        tokens.push_back(line.substr(start, index - start));
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
    }
    return tokens;
}

bool parse_integer(const string &token, long long &value) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start == token.size()) {
        return false;
    }
    for (size_t index = start; index < token.size(); ++index) {
        if (token[index] < '0' || token[index] > '9') {
            return false;
        }
    }
    try {
        value = stoll(token);
    } catch (...) {
        return false;
    }
    return true;
}

bool parse_command(const vector<string> &tokens, string &name, vector<string> &args,
                   string &error) {
    if (tokens.empty()) {
        name.clear();
        args.clear();
        error.clear();
        return false;
    }
    name = tokens[0];
    for (char &ch : name) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    args.assign(tokens.begin() + 1, tokens.end());
    error.clear();
    if (!is_known_command(name)) {
        error = "CMD";
        return true;
    }
    if (static_cast<int>(args.size()) != expected_arity(name)) {
        error = "SYNTAX";
        return true;
    }
    return true;
}

bool parse_level(const string &token, int &level) {
    long long value = 0;
    if (!parse_integer(token, value)) {
        return false;
    }
    if (value < 1 || value > LEVEL_COUNT) {
        return false;
    }
    level = static_cast<int>(value);
    return true;
}

bool parse_direction(const string &token, string &direction) {
    direction = token;
    for (char &ch : direction) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (direction == "N" || direction == "S" || direction == "E" || direction == "W") {
        return true;
    }
    return false;
}

bool parse_positive(const string &token, int maximum, int &value) {
    long long parsed = 0;
    if (!parse_integer(token, parsed)) {
        return false;
    }
    if (parsed < 1 || parsed > maximum) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}
