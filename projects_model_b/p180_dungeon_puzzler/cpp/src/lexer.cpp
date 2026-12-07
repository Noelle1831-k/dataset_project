#include "common.hpp"

namespace engine {

using namespace std;

namespace {

bool ascii_alpha(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        const bool lower = ch >= 'a' && ch <= 'z';
        const bool upper = ch >= 'A' && ch <= 'Z';
        if (!lower && !upper) {
            return false;
        }
    }
    return true;
}

bool lower_alpha(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (ch < 'a' || ch > 'z') {
            return false;
        }
    }
    return true;
}

bool key_bounds(const string &key, i64 &lo, i64 &hi) {
    if (key == "maxhp") { lo = 10; hi = 1000; return true; }
    if (key == "focus") { lo = 1; hi = 200; return true; }
    if (key == "tier") { lo = 1; hi = 5; return true; }
    if (key == "reward") { lo = 10; hi = 900; return true; }
    if (key == "cost") { lo = 1; hi = 25; return true; }
    if (key == "n") { lo = 1; hi = 1000; return true; }
    if (key == "minreward") { lo = 0; hi = 900; return true; }
    if (key == "k") { lo = 0; hi = 1000; return true; }
    return false;
}

bool schema_for(const string &cmd, vector<string> &required, vector<string> &optional) {
    required.clear();
    optional.clear();
    if (cmd == "INIT") {
        optional = {"maxhp", "focus"};
        return true;
    }
    if (cmd == "ROOM") {
        required = {"id", "tier", "reward", "cost"};
        return true;
    }
    if (cmd == "ENTER" || cmd == "HINT" || cmd == "SOLVE") {
        required = {"room"};
        return true;
    }
    if (cmd == "ROLLBACK") {
        required = {"n"};
        return true;
    }
    if (cmd == "FILTER") {
        optional = {"state", "tier", "minreward", "id", "sort", "k"};
        return true;
    }
    if (cmd == "STATS" || cmd == "EXIT" || cmd == "QUIT") {
        return true;
    }
    return false;
}

bool in_list(const vector<string> &items, const string &value) {
    return find(items.begin(), items.end(), value) != items.end();
}

vector<string> whitespace_split(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        const size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        if (index > start) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

}  // namespace

bool Args::has(const string &key) const {
    for (const auto &pair : pairs) {
        if (pair.first == key) {
            return true;
        }
    }
    return false;
}

string Args::get(const string &key) const {
    for (const auto &pair : pairs) {
        if (pair.first == key) {
            return pair.second;
        }
    }
    return "";
}

i64 Args::number(const string &key, i64 fallback) const {
    i64 parsed = 0;
    if (!lex_int_value(get(key), parsed)) {
        return fallback;
    }
    return parsed;
}

string lex_trim(const string &text) {
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end && isspace(static_cast<unsigned char>(text[begin])) ) {
        ++begin;
    }
    while (end > begin && isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(begin, end - begin);
}

bool lex_int_value(const string &text, i64 &out) {
    if (text.empty() || text.size() > 9) {
        return false;
    }
    i64 value = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    out = value;
    return true;
}

bool lex_valid_id(const string &text) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    for (char ch : text) {
        const bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        const bool digit = ch >= '0' && ch <= '9';
        if (alpha || digit || ch == '-' || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool lex_parse(const string &line, string &cmd, Args &args, string &error) {
    const vector<string> tokens = whitespace_split(line);
    cmd.clear();
    args.pairs.clear();
    error.clear();
    if (tokens.empty()) {
        return false;
    }
    if (tokens.size() > 10) {
        error = "ERR SYNTAX too_many_tokens";
        return false;
    }
    const string head = tokens[0];
    if (head.size() > 32 || !ascii_alpha(head)) {
        error = "ERR SYNTAX bad_token";
        return false;
    }
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string &token = tokens[index];
        const size_t eq = token.find('=');
        if (token.size() > 32 || eq == string::npos || token.find('=', eq + 1) != string::npos) {
            error = "ERR SYNTAX bad_token";
            return false;
        }
        const string key = token.substr(0, eq);
        const string value = token.substr(eq + 1);
        if (key.empty() || value.empty() || !lower_alpha(key)) {
            error = "ERR SYNTAX bad_token";
            return false;
        }
        if (args.has(key)) {
            error = "ERR SYNTAX dup_key=" + key;
            return false;
        }
        args.pairs.push_back(make_pair(key, value));
    }
    cmd = head;
    for (char &ch : cmd) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return true;
}

string lex_validate(const string &cmd, const Args &args) {
    vector<string> required;
    vector<string> optional;
    if (!schema_for(cmd, required, optional)) {
        return "ERR SYNTAX unknown_cmd=" + cmd;
    }
    for (const auto &pair : args.pairs) {
        const string &key = pair.first;
        if (in_list(required, key) || in_list(optional, key)) {
            continue;
        }
        i64 lo = 0;
        i64 hi = 0;
        if (key_bounds(key, lo, hi) || key == "state" || key == "sort" ||
            key == "id" || key == "room") {
            return "ERR SYNTAX extra_arg";
        }
        return "ERR SYNTAX unknown_key=" + key;
    }
    for (const auto &key : required) {
        if (!args.has(key)) {
            return "ERR SYNTAX missing_key=" + key;
        }
    }
    for (const auto &pair : args.pairs) {
        const string &key = pair.first;
        const string &value = pair.second;
        if (key == "id" || key == "room") {
            if (!lex_valid_id(value)) {
                return "ERR ARG " + key;
            }
            continue;
        }
        if (key == "state") {
            if (value != "LOCKED" && value != "OPEN" && value != "SOLVED") {
                return "ERR ARG state";
            }
            continue;
        }
        if (key == "sort") {
            if (value != "id" && value != "reward" && value != "tier") {
                return "ERR ARG sort";
            }
            continue;
        }
        i64 lo = 0;
        i64 hi = 0;
        key_bounds(key, lo, hi);
        i64 number = 0;
        if (!lex_int_value(value, number) || number < lo || number > hi) {
            return "ERR ARG " + key;
        }
    }
    return "";
}

}  // namespace engine
