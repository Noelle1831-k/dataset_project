#include "common.hpp"

using namespace std;
using namespace engine;

const char *engine::status_code(Status status) {
    switch (status) {
    case Status::Syntax: return "SYNTAX";
    case Status::BadArg: return "ARG";
    case Status::Range: return "RANGE";
    case Status::Unknown: return "UNKNOWN";
    case Status::Duplicate: return "DUPLICATE";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "EMPTY";
    default: return "OK";
    }
}

bool engine::lex_identifier(const string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (char ch : text) {
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

ParseResult engine::lex_parse(const string &line) {
    ParseResult result;
    istringstream stream(line);
    string token;
    vector<string> tokens;
    while (stream >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty()) {
        result.blank = true;
        return result;
    }
    string command = tokens[0] == "QUIT" ? "EXIT" : tokens[0];
    if (command == "EXIT") {
        result.command = command;
        if (tokens.size() == 1) {
            result.stop = true;
        } else {
            result.status = Status::BadArg;
        }
        return result;
    }
    static const set<string> known = {
        "REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
        "INSPECT", "LEADERBOARD", "REPORT"
    };
    if (known.count(command) == 0) {
        result.status = Status::Unknown;
        return result;
    }
    result.command = command;
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string &item = tokens[index];
        size_t equals = item.find('=');
        if (equals == string::npos || item.find('=', equals + 1) != string::npos) {
            result.status = Status::Syntax;
            return result;
        }
        string key = item.substr(0, equals);
        string value = item.substr(equals + 1);
        if (key.empty() || value.empty() || result.fields.count(key) != 0) {
            result.status = Status::Syntax;
            return result;
        }
        result.fields[key] = value;
    }
    return result;
}

Status engine::lex_parse_int(const string &text, i64 low, i64 high, i64 &value) {
    if (text.empty() || (text.size() > 1 && text[0] == '0')) {
        return Status::BadArg;
    }
    for (char ch : text) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return Status::BadArg;
        }
    }
    if (text.size() > 12) {
        return Status::Range;
    }
    try {
        long long parsed = stoll(text);
        if (parsed < low || parsed > high) {
            return Status::Range;
        }
        value = parsed;
    } catch (...) {
        return Status::Range;
    }
    return Status::Ok;
}

bool engine::lex_has_exact_keys(const map<string, string> &fields,
                                const set<string> &allowed) {
    for (const auto &entry : fields) {
        if (allowed.count(entry.first) == 0) {
            return false;
        }
    }
    return true;
}
