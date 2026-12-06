#include "app.hpp"

using namespace std;

const vector<string> KINDS = {"GRUNT", "SWARM", "BRUTE", "ELITE"};
const int MAX_ENEMIES = 200;
const int AMMO_CAP = 30;

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

vector<string> tokenize(const string &line) {
    vector<string> parts;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && is_space(line[pos])) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        size_t start = pos;
        while (pos < line.size() && !is_space(line[pos])) {
            pos += 1;
        }
        parts.push_back(line.substr(start, pos - start));
    }
    return parts;
}

vector<string> split_args(const string &line, string &verb) {
    vector<string> parts = tokenize(line);
    vector<string> args;
    if (parts.empty()) {
        verb = "";
        return args;
    }
    verb = parts[0];
    for (size_t index = 1; index < parts.size(); index += 1) {
        args.push_back(parts[index]);
    }
    return args;
}

int parse_int_code(const string &text, int low, int high, const string &code) {
    if (text.empty()) {
        throw CmdError(code);
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start >= text.size()) {
        throw CmdError(code);
    }
    for (size_t index = start; index < text.size(); index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            throw CmdError(code);
        }
    }
    long long value = 0;
    for (size_t index = start; index < text.size(); index += 1) {
        value = value * 10 + (text[index] - '0');
        if (value > 1000000000LL) {
            throw CmdError(code);
        }
    }
    if (text[0] == '-') {
        value = -value;
    }
    if (value < static_cast<long long>(low) || value > static_cast<long long>(high)) {
        throw CmdError(code);
    }
    return static_cast<int>(value);
}

int parse_int(const string &text, int low, int high) {
    return parse_int_code(text, low, high, "ARGS");
}

string parse_id(const string &text) {
    if (text.size() == 0 || text.size() > 16) {
        throw CmdError("ARGS");
    }
    for (size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            throw CmdError("ARGS");
        }
    }
    return text;
}

string parse_kind(const string &text) {
    for (size_t index = 0; index < KINDS.size(); index += 1) {
        if (KINDS[index] == text) {
            return text;
        }
    }
    throw CmdError("KIND");
}

bool is_known_verb(const string &verb) {
    return verb == "INIT" || verb == "SPAWN" || verb == "ATTACK" || verb == "TICK" ||
           verb == "UNDO" || verb == "LIST" || verb == "STATS" || verb == "QUIT";
}
