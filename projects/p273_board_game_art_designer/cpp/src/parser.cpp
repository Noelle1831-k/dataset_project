#include "app.hpp"

using namespace std;

namespace artstudio {

bool parseIntStrict(const string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long magnitude = 0;
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        magnitude = magnitude * 10 + static_cast<long long>(text[i] - '0');
        if (magnitude > 1000000000LL) {
            return false;
        }
    }
    value = magnitude * sign;
    return true;
}

bool inRange(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

string normalizeKind(const string &text) {
    string value;
    for (char ch : text) {
        value.push_back(static_cast<char>(tolower(static_cast<unsigned char>(ch))));
    }
    if (value == "board" || value == "card" || value == "token") {
        return value;
    }
    return "";
}

bool validName(const string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (char ch : text) {
        bool digit = ch >= '0' && ch <= '9';
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        if (!digit && !letter && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

static bool badArity(size_t actual, size_t expected, string &error) {
    if (actual != expected) {
        error = "ERR SYNTAX";
        return true;
    }
    return false;
}

bool parseAdd(const vector<string> &args, AddArgs &out, string &error) {
    if (badArity(args.size(), 6, error)) {
        return false;
    }
    long long id = 0;
    if (!parseIntStrict(args[0], id) || !inRange(id, 1, MAX_ID)) {
        error = "ERR ID";
        return false;
    }
    string kind = normalizeKind(args[1]);
    if (kind.empty()) {
        error = "ERR KIND";
        return false;
    }
    if (!validName(args[2])) {
        error = "ERR ARG";
        return false;
    }
    long long palette = 0;
    long long complexity = 0;
    long long layer = 0;
    bool parsed = parseIntStrict(args[3], palette) &&
                  parseIntStrict(args[4], complexity) &&
                  parseIntStrict(args[5], layer);
    if (!parsed || !inRange(palette, 1, 8) || !inRange(complexity, 0, 100) ||
        !inRange(layer, 0, 5)) {
        error = "ERR ARG";
        return false;
    }
    out.id = id;
    out.kind = kind;
    out.name = args[2];
    out.palette = static_cast<int>(palette);
    out.complexity = static_cast<int>(complexity);
    out.layer = static_cast<int>(layer);
    return true;
}

bool parseUpdate(const vector<string> &args, UpdateArgs &out, string &error) {
    if (badArity(args.size(), 4, error)) {
        return false;
    }
    long long id = 0;
    if (!parseIntStrict(args[0], id) || !inRange(id, 1, MAX_ID)) {
        error = "ERR ID";
        return false;
    }
    long long palette = 0;
    long long complexity = 0;
    long long layer = 0;
    bool parsed = parseIntStrict(args[1], palette) &&
                  parseIntStrict(args[2], complexity) &&
                  parseIntStrict(args[3], layer);
    if (!parsed || !inRange(palette, 1, 8) || !inRange(complexity, 0, 100) ||
        !inRange(layer, 0, 5)) {
        error = "ERR ARG";
        return false;
    }
    out.id = id;
    out.palette = static_cast<int>(palette);
    out.complexity = static_cast<int>(complexity);
    out.layer = static_cast<int>(layer);
    return true;
}

bool parseQuery(const vector<string> &args, QueryArgs &out, string &error) {
    if (badArity(args.size(), 3, error)) {
        return false;
    }
    out.kind = args[0] == "ALL" || args[0] == "all" ? "all" : normalizeKind(args[0]);
    if (out.kind.empty()) {
        error = "ERR KIND";
        return false;
    }
    long long low = 0;
    long long high = 0;
    if (!parseIntStrict(args[1], low) || !parseIntStrict(args[2], high) ||
        !inRange(low, 0, 100) || !inRange(high, 0, 5)) {
        error = "ERR ARG";
        return false;
    }
    out.low = static_cast<int>(low);
    out.high = static_cast<int>(high);
    return true;
}

bool parseRank(const vector<string> &args, RankArgs &out, string &error) {
    if (badArity(args.size(), 2, error)) {
        return false;
    }
    out.kind = args[0] == "ALL" || args[0] == "all" ? "all" : normalizeKind(args[0]);
    if (out.kind.empty()) {
        error = "ERR KIND";
        return false;
    }
    long long limit = 0;
    if (!parseIntStrict(args[1], limit) || !inRange(limit, 1, 128)) {
        error = "ERR ARG";
        return false;
    }
    out.limit = static_cast<int>(limit);
    return true;
}

bool parseUndo(const vector<string> &args, long long &count, string &error) {
    if (badArity(args.size(), 1, error)) {
        return false;
    }
    if (!parseIntStrict(args[0], count)) {
        error = "ERR SYNTAX";
        return false;
    }
    if (count <= 0) {
        error = "ERR ARG";
        return false;
    }
    return true;
}

}  // namespace artstudio
