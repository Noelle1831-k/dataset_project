#include "app.hpp"

using namespace std;

vector<string> split_tokens(const string &line) {
    vector<string> tokens;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t' ||
                                     line[pos] == '\r' || line[pos] == '\n')) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        size_t start = pos;
        while (pos < line.size() && line[pos] != ' ' && line[pos] != '\t' &&
               line[pos] != '\r' && line[pos] != '\n') {
            pos += 1;
        }
        tokens.push_back(line.substr(start, pos - start));
    }
    return tokens;
}

bool parse_int(const string &token, int &value) {
    size_t pos = 0;
    int sign = 1;
    if (pos < token.size() && (token[pos] == '+' || token[pos] == '-')) {
        if (token[pos] == '-') {
            sign = -1;
        }
        pos += 1;
    }
    if (pos >= token.size()) {
        return false;
    }
    long long number = 0;
    while (pos < token.size()) {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
        if (number > MAX_ABS_INT) {
            return false;
        }
        pos += 1;
    }
    int result = static_cast<int>(number) * sign;
    if (result < -MAX_ABS_INT || result > MAX_ABS_INT) {
        return false;
    }
    value = result;
    return true;
}

Command read_command(const string &line) {
    Command command;
    command.empty = true;
    vector<string> tokens = split_tokens(line);
    if (tokens.empty()) {
        return command;
    }
    command.name = tokens[0];
    for (size_t i = 0; i < command.name.size(); ++i) {
        if (command.name[i] >= 'a' && command.name[i] <= 'z') {
            command.name[i] = static_cast<char>(command.name[i] - 32);
        }
    }
    for (size_t i = 1; i < tokens.size(); ++i) {
        command.args.push_back(tokens[i]);
    }
    command.empty = false;
    return command;
}
