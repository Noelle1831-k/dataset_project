#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::lex_split(const string &line) {
    vector<string> tokens;
    string current;
    for (char ch : line) {
        if (isspace(static_cast<unsigned char>(ch))) {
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

bool engine::lex_identifier(const string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        unsigned char c = static_cast<unsigned char>(ch);
        if (!isalnum(c) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool engine::lex_game_code(const string &text) {
    if (text.size() < 2 || text.size() > 8) {
        return false;
    }
    for (char ch : text) {
        if (!(ch >= 'A' && ch <= 'Z') && !(ch >= '0' && ch <= '9')) {
            return false;
        }
    }
    return true;
}

bool engine::lex_strategy_token(const string &text) {
    return text == "AGGRO" || text == "BALANCED" || text == "DEFENSIVE";
}

bool engine::lex_number(const string &text, i64 &value) {
    if (text.empty()) {
        return false;
    }
    i64 parsed = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        int digit = ch - '0';
        if (parsed > (LLONG_MAX - digit) / 10) {
            return false;
        }
        parsed = parsed * 10 + digit;
    }
    value = parsed;
    return true;
}

Status engine::lex_checked(const string &text, i64 low, i64 high, i64 &value) {
    i64 parsed = 0;
    if (!lex_number(text, parsed)) {
        return Status::Arg;
    }
    if (parsed < low || parsed > high) {
        return Status::Range;
    }
    value = parsed;
    return Status::Ok;
}

bool engine::lex_command_shape(const vector<string> &tokens) {
    if (tokens.empty()) {
        return false;
    }
    const string &name = tokens[0];
    if (name == "EXIT" || name == "QUIT") {
        return tokens.size() == 1;
    }
    if (name == "REGISTER") return tokens.size() == 5;
    if (name == "RECORD") return tokens.size() == 4;
    if (name == "PREDICT") return tokens.size() == 3;
    if (name == "INSPECT" || name == "STATS" || name == "ROLLBACK") {
        return tokens.size() == 2;
    }
    if (name == "LEADERBOARD") {
        return tokens.size() == 2 || tokens.size() == 3;
    }
    return false;
}

string engine::status_error(Status status) {
    if (status == Status::Arg) return "ERR ARG";
    if (status == Status::Range) return "ERR RANGE";
    if (status == Status::NotFound) return "ERR NOTFOUND";
    if (status == Status::Empty) return "ERR EMPTY";
    if (status == Status::Dup) return "ERR DUP";
    if (status == Status::Syntax) return "ERR SYNTAX";
    return "";
}
