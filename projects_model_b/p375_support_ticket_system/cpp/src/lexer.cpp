#include "common.hpp"
using namespace std;
using namespace engine;

static const unordered_set<string> COMMANDS = {
    "REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "INSPECT", "EXIT", "QUIT"};
static const unordered_set<string> CATEGORIES = {
    "billing", "technical", "account", "feature", "other"};
static const unordered_set<string> STATUSES = {
    "OPEN", "WORKING", "ESCALATED", "RESOLVED", "CLOSED"};

Command engine::lex_parse(const string& line) {
    Command result;
    istringstream stream(line);
    string token;
    if (!(stream >> token)) {
        result.error = "EMPTY";
        return result;
    }
    result.name = token;
    for (char& ch : result.name) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (COMMANDS.count(result.name) == 0) {
        result.error = "COMMAND";
        return result;
    }
    while (stream >> token) {
        size_t eq = token.find('=');
        if (eq == string::npos || eq == 0 || eq + 1 == token.size()) {
            result.error = "SYNTAX";
            return result;
        }
        string key = token.substr(0, eq);
        for (char& ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (result.pairs.count(key) != 0) {
            result.error = "SYNTAX";
            return result;
        }
        result.pairs[key] = token.substr(eq + 1);
    }
    result.ok = true;
    return result;
}

bool engine::lex_exact(const unordered_map<string, string>& pairs,
                       initializer_list<const char*> names) {
    if (pairs.size() != names.size()) {
        return false;
    }
    for (const char* name : names) {
        if (pairs.count(name) == 0) {
            return false;
        }
    }
    return true;
}

bool engine::lex_id(const string& raw) {
    if (raw.empty() || raw.size() > 12) {
        return false;
    }
    for (char ch : raw) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool engine::lex_agent(const string& raw) {
    if (raw.empty() || raw.size() > 10) {
        return false;
    }
    for (char ch : raw) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool engine::lex_int(const string& raw, i64& value) {
    if (raw.empty() || raw.size() > 9) {
        return false;
    }
    for (char ch : raw) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    value = stoll(raw);
    return true;
}

bool engine::lex_priority(const string& raw, int& value) {
    i64 decoded = 0;
    if (!lex_int(raw, decoded) || decoded < 1 || decoded > 5) {
        return false;
    }
    value = static_cast<int>(decoded);
    return true;
}

bool engine::lex_category(const string& raw) {
    return CATEGORIES.count(raw) != 0;
}

bool engine::lex_status(const string& raw) {
    return STATUSES.count(raw) != 0;
}
