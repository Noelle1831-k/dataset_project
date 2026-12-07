#include "app.hpp"

using namespace std;

vector<string> tokenizeLine(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool isValidId(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

int parseIntStrict(const string &text, int low, int high) {
    size_t pos = 0;
    bool negative = false;
    if (pos < text.size() && text[pos] == '-') {
        negative = true;
        pos += 1;
    }
    if (pos >= text.size()) {
        throw ParseError("ERR_VALUE");
    }
    if (text.size() - pos > 1 && text[pos] == '0') {
        throw ParseError("ERR_VALUE");
    }
    long long value = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            throw ParseError("ERR_VALUE");
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000) {
            throw ParseError("ERR_VALUE");
        }
        pos += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw ParseError("ERR_VALUE");
    }
    return static_cast<int>(value);
}

string parseTeam(const string &text, bool allow_all) {
    if (text == "A" || text == "B" || (allow_all && text == "ALL")) {
        return text;
    }
    throw ParseError("ERR_TEAM");
}

string parseStatus(const string &text) {
    if (text == "ALIVE" || text == "DEAD" || text == "ALL") {
        return text;
    }
    throw ParseError("ERR_STATUS");
}

AddArgs parseAdd(const vector<string> &args) {
    if (args.size() != 6) {
        throw ParseError("ERR_ARG_COUNT");
    }
    if (!isValidId(args[0])) {
        throw ParseError("ERR_ID");
    }
    string team = parseTeam(args[1], false);
    AddArgs result;
    result.id = args[0];
    result.team = team[0];
    result.hp = parseIntStrict(args[2], 1, 5000);
    result.atk = parseIntStrict(args[3], 0, 1000);
    result.def = parseIntStrict(args[4], 0, 1000);
    result.spd = parseIntStrict(args[5], 0, 1000);
    return result;
}

UpdateArgs parseUpdate(const vector<string> &args) {
    if (args.size() != 3) {
        throw ParseError("ERR_ARG_COUNT");
    }
    if (!isValidId(args[0])) {
        throw ParseError("ERR_ID");
    }
    UpdateArgs result;
    result.id = args[0];
    result.field = args[1];
    result.is_team = false;
    result.number = 0;
    result.team = 'A';
    if (result.field == "team") {
        result.is_team = true;
        result.team = parseTeam(args[2], false)[0];
    } else if (result.field == "hp") {
        result.number = parseIntStrict(args[2], 1, 5000);
    } else if (result.field == "atk" || result.field == "def" || result.field == "spd") {
        result.number = parseIntStrict(args[2], 0, 1000);
    } else {
        throw ParseError("ERR_FIELD");
    }
    return result;
}

QueryArgs parseQuery(const vector<string> &args) {
    if (args.size() != 2) {
        throw ParseError("ERR_ARG_COUNT");
    }
    QueryArgs result;
    result.team = parseTeam(args[0], true);
    result.status = parseStatus(args[1]);
    return result;
}

int parseRank(const vector<string> &args) {
    if (args.size() != 1) {
        throw ParseError("ERR_ARG_COUNT");
    }
    return parseIntStrict(args[0], 1, 64);
}

string parseStats(const vector<string> &args) {
    if (args.size() != 1) {
        throw ParseError("ERR_ARG_COUNT");
    }
    return parseTeam(args[0], true);
}
