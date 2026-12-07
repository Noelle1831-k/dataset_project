#include "app.hpp"

using namespace std;

static bool valid_token(const string &text, size_t limit, bool allow_dot) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (size_t index = 0; index < text.size(); index += 1) {
        unsigned char ch = static_cast<unsigned char>(text[index]);
        if (isalnum(ch) || ch == '_' || ch == '-') {
            continue;
        }
        if (allow_dot && ch == '.') {
            continue;
        }
        return false;
    }
    return true;
}

static bool parse_integer(const string &text, long long low, long long high, long long &value) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[index] == '+' || text[index] == '-') {
        negative = text[index] == '-';
        index += 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long parsed = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        index += 1;
    }
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

string trim_text(const string &text) {
    size_t start = 0;
    size_t finish = text.size();
    while (start < finish && isspace(static_cast<unsigned char>(text[start]))) {
        start += 1;
    }
    while (finish > start && isspace(static_cast<unsigned char>(text[finish - 1]))) {
        finish -= 1;
    }
    return text.substr(start, finish - start);
}

static ParseResult make_error(const string &code) {
    ParseResult result;
    result.ok = false;
    result.error = code;
    return result;
}

ParseResult parse_line(const string &line) {
    ParseResult result;
    string cleaned = trim_text(line);
    if (cleaned.empty()) {
        result.blank = true;
        return result;
    }
    istringstream stream(cleaned);
    vector<string> parts;
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    size_t expected = 999;
    const string &cmd = parts[0];
    if (cmd == "CREATE") {
        expected = 2;
    } else if (cmd == "ADD") {
        expected = 3;
    } else if (cmd == "DEL") {
        expected = 2;
    } else if (cmd == "LIST") {
        expected = 0;
    } else if (cmd == "RANGE") {
        expected = 3;
    } else if (cmd == "STATS" || cmd == "TREND") {
        expected = 1;
    } else if (cmd == "FORECAST") {
        expected = 2;
    } else if (cmd == "RANK") {
        expected = 1;
    } else if (cmd == "UNDO") {
        expected = 0;
    } else {
        return make_error("UNKNOWN");
    }
    if (parts.size() - 1 != expected) {
        return make_error("SYNTAX");
    }
    result.command.cmd = cmd;
    if (cmd == "CREATE" || cmd == "ADD" || cmd == "DEL" || cmd == "RANGE" ||
        cmd == "STATS" || cmd == "TREND" || cmd == "FORECAST") {
        if (!valid_token(parts[1], 12, false)) {
            return make_error("ID");
        }
        result.command.id = parts[1];
    }
    long long parsed = 0;
    if (cmd == "CREATE") {
        if (!valid_token(parts[2], 20, true)) {
            return make_error("ARGS");
        }
        result.command.label = parts[2];
    } else if (cmd == "ADD") {
        if (!parse_integer(parts[2], 0, 10000, parsed)) {
            return make_error("ARGS");
        }
        result.command.x = static_cast<int>(parsed);
        if (!parse_integer(parts[3], -1000000, 1000000, parsed)) {
            return make_error("ARGS");
        }
        result.command.y = parsed;
    } else if (cmd == "DEL") {
        if (!parse_integer(parts[2], 0, 10000, parsed)) {
            return make_error("ARGS");
        }
        result.command.x = static_cast<int>(parsed);
    } else if (cmd == "RANGE") {
        if (!parse_integer(parts[2], 0, 10000, parsed)) {
            return make_error("ARGS");
        }
        result.command.lo = static_cast<int>(parsed);
        if (!parse_integer(parts[3], 0, 10000, parsed)) {
            return make_error("ARGS");
        }
        result.command.hi = static_cast<int>(parsed);
        if (result.command.lo > result.command.hi) {
            return make_error("RANGE");
        }
    } else if (cmd == "FORECAST") {
        if (!parse_integer(parts[2], 1, 100, parsed)) {
            return make_error("ARGS");
        }
        result.command.steps = static_cast<int>(parsed);
    } else if (cmd == "RANK") {
        if (!parse_integer(parts[1], 0, 100, parsed)) {
            return make_error("ARGS");
        }
        result.command.k = static_cast<int>(parsed);
    }
    return result;
}
