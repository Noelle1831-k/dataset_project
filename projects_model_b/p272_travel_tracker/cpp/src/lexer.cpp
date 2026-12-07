#include "common.hpp"
using namespace std;
using namespace engine;

string engine::codeName(Status status) {
    switch (status) {
        case Status::Ok: return "";
        case Status::BadCmd: return "BAD_CMD";
        case Status::Syntax: return "SYNTAX";
        case Status::DupField: return "DUP_FIELD";
        case Status::MissingArg: return "MISSING_ARG";
        case Status::BadArg: return "BAD_ARG";
        case Status::BadInt: return "BAD_INT";
        case Status::Range: return "RANGE";
        case Status::Exists: return "EXISTS";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
    }
    return "SYNTAX";
}

bool engine::parseInt(const string &text, i64 low, i64 high, i64 &value, Status &error) {
    if (text.empty()) { error = Status::BadInt; return false; }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size()) { error = Status::BadInt; return false; }
    i64 parsed = 0;
    for (size_t i = start; i < text.size(); ++i) {
        char ch = text[i];
        if (ch < '0' || ch > '9') { error = Status::BadInt; return false; }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 1000000000LL) { error = Status::Range; return false; }
    }
    if (start == 1) parsed = -parsed;
    if (parsed < low || parsed > high) { error = Status::Range; return false; }
    value = parsed;
    error = Status::Ok;
    return true;
}

bool engine::parseWord(const string &text, size_t maxLen, string &value, Status &error) {
    if (text.empty() || text.size() > maxLen) { error = Status::BadArg; return false; }
    for (char ch : text) {
        bool valid = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!valid) { error = Status::BadArg; return false; }
    }
    value = text;
    error = Status::Ok;
    return true;
}

static bool parseFields(const vector<string> &tokens, map<string, string> &fields, Status &error) {
    for (const string &token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos) { error = Status::Syntax; return false; }
        string key = token.substr(0, at);
        string value = token.substr(at + 1);
        if (key.empty() || value.empty()) { error = Status::Syntax; return false; }
        if (fields.find(key) != fields.end()) { error = Status::DupField; return false; }
        fields[key] = value;
    }
    error = Status::Ok;
    return true;
}

optional<Command> engine::parseLine(const string &raw) {
    istringstream input(raw);
    vector<string> tokens;
    string token;
    while (input >> token) tokens.push_back(token);
    if (tokens.empty()) return nullopt;
    for (char &ch : tokens[0]) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    static const string commands[] = {"ADD", "UPDATE", "REMOVE", "ROLLBACK", "FILTER",
                                      "LEADERBOARD", "REPORT", "EXIT", "QUIT"};
    bool known = false;
    for (const string &name : commands) if (tokens[0] == name) known = true;
    Command command;
    command.name = tokens[0];
    if (!known) { command.error = Status::BadCmd; return command; }
    vector<string> rest(tokens.begin() + 1, tokens.end());
    if (!parseFields(rest, command.fields, command.error)) return command;
    return command;
}
