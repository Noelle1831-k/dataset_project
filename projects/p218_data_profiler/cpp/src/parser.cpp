#include "app.hpp"

using namespace std;

vector<string> split_line(const string &line) {
    vector<string> tokens;
    string token;
    for (size_t i = 0; i < line.size(); i += 1) {
        unsigned char ch = static_cast<unsigned char>(line[i]);
        if (isspace(ch)) {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        } else {
            token.push_back(line[i]);
        }
    }
    if (!token.empty()) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_integer(const string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    for (size_t i = start; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    try {
        out = stoll(text);
    } catch (const exception &) {
        return false;
    }
    return true;
}

bool parse_id(const string &text, int &out) {
    long long value = 0;
    if (!parse_integer(text, value) || value <= 0 || value > MAX_ID) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_score(const string &text, int &out) {
    if (text == "_") {
        out = -1;
        return true;
    }
    long long value = 0;
    if (!parse_integer(text, value) || value < 0 || value > MAX_SCORE) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool validate_text(const string &text, string &out) {
    if (text.empty() || static_cast<int>(text.size()) > MAX_TOKEN) {
        return false;
    }
    out = text;
    return true;
}

bool valid_field(const string &field) {
    return field == "name" || field == "score" || field == "city";
}

ParsedCommand::ParsedCommand() : valid(false), command(), args() {
}

ParsedCommand parse_command(const vector<string> &tokens) {
    ParsedCommand parsed;
    if (tokens.empty()) {
        return parsed;
    }
    string command = tokens[0];
    for (size_t i = 0; i < command.size(); i += 1) {
        command[i] = static_cast<char>(toupper(command[i]));
    }
    size_t count = tokens.size();
    bool known = command == "CREATE" || command == "UPDATE" || command == "DELETE" ||
        command == "UNDO" || command == "QUERY" || command == "RANK" ||
        command == "PROFILE" || command == "QUIT";
    if (!known) {
        return parsed;
    }
    int wanted = 1;
    if (command == "CREATE") {
        wanted = 5;
    } else if (command == "UPDATE" || command == "QUERY") {
        wanted = 4;
    } else if (command == "DELETE" || command == "RANK") {
        wanted = 2;
    }
    if (static_cast<int>(count) != wanted) {
        return parsed;
    }
    parsed.valid = true;
    parsed.command = command;
    for (size_t i = 1; i < count; i += 1) {
        parsed.args.push_back(tokens[i]);
    }
    return parsed;
}
