#include "common.hpp"

using namespace std;
using namespace engine;

static const map<string, vector<string>> COMMAND_KEYS = {
    {"LOAD", {"id", "bpm", "gain", "beats"}},
    {"UPDATE", {"id", "bpm", "gain"}},
    {"REMOVE", {"id"}},
    {"BLEND", {"out", "a", "b", "fade", "shift"}},
    {"ROLLBACK", {"steps"}},
    {"INSPECT", {"id"}},
    {"LEADERBOARD", {"metric", "n"}},
};

ParsedLine engine::lex_parse_line(const string &line) {
    ParsedLine parsed;
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    if (tokens.empty()) return parsed;
    const string &command = tokens[0];
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() == 1) {
            parsed.command = "STOP";
            parsed.stop = true;
        } else {
            parsed.status = Status::Syntax;
        }
        return parsed;
    }
    auto allowed = COMMAND_KEYS.find(command);
    if (allowed == COMMAND_KEYS.end()) {
        parsed.status = Status::Syntax;
        return parsed;
    }
    for (size_t i = 1; i < tokens.size(); ++i) {
        const string &item = tokens[i];
        size_t equals = item.find('=');
        if (equals == string::npos || item.find('=', equals + 1) != string::npos) {
            parsed.status = Status::Syntax;
            return parsed;
        }
        string key = item.substr(0, equals);
        string value = item.substr(equals + 1);
        if (key.empty() || value.empty() || parsed.args.count(key) != 0) {
            parsed.status = Status::Syntax;
            return parsed;
        }
        parsed.args[key] = value;
    }
    if (parsed.args.size() != allowed->second.size()) {
        parsed.status = Status::Syntax;
        return parsed;
    }
    for (const string &key : allowed->second) {
        if (parsed.args.count(key) == 0) {
            parsed.status = Status::Syntax;
            return parsed;
        }
    }
    parsed.command = command;
    return parsed;
}

bool engine::lex_valid_id(const string &value) {
    if (value.empty() || value.size() > 16) return false;
    for (char ch : value) {
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) return false;
    }
    return true;
}

bool engine::lex_parse_int(const string &text, i64 &out) {
    if (text.empty()) return false;
    size_t index = 0;
    i64 sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        index = 1;
    }
    if (index >= text.size() || text.size() - index > 9) return false;
    i64 value = 0;
    for (; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') return false;
        value = value * 10 + (text[index] - '0');
    }
    out = value * sign;
    return true;
}

bool engine::lex_int_arg(const map<string, string> &args, const string &key,
                         i64 low, i64 high, i64 &out) {
    auto found = args.find(key);
    if (found == args.end() || !lex_parse_int(found->second, out)) return false;
    return out >= low && out <= high;
}
