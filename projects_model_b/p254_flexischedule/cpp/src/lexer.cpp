#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const map<string, set<string>> &allowed() {
    static const map<string, set<string>> table = {
        {"REGISTER", {"id", "title", "priority", "duration", "window", "category", "status"}},
        {"UPDATE", {"id", "title", "priority", "duration", "window", "category", "status"}},
        {"REMOVE", {"id"}}, {"ROLLBACK", {"steps"}},
        {"FILTER", {"category", "status", "priority", "priority_min", "priority_max", "window", "min_slack"}},
        {"LEADERBOARD", {"metric", "k", "category", "status"}},
        {"REPORT", {}}, {"EXIT", {}}, {"QUIT", {}},
    };
    return table;
}

map<string, string> decode_pairs(const vector<string> &parts) {
    map<string, string> pairs;
    for (const string &token : parts) {
        size_t eq = token.find('=');
        if (eq == string::npos || eq == 0 || eq + 1 == token.size() ||
            token.find('=', eq + 1) != string::npos || pairs.count(token.substr(0, eq))) {
            throw ParseError{"E_SYNTAX"};
        }
        pairs[token.substr(0, eq)] = token.substr(eq + 1);
    }
    return pairs;
}
} // namespace

Parsed engine::lexer_tokenize(const string &line) {
    Parsed parsed;
    istringstream input(line);
    vector<string> parts;
    string token;
    while (input >> token) parts.push_back(token);
    if (parts.empty()) {
        parsed.blank = true;
        return parsed;
    }
    parsed.command = parts[0];
    for (char &ch : parsed.command) ch = static_cast<char>(toupper(ch));
    auto found = allowed().find(parsed.command);
    if (found == allowed().end()) {
        parsed.error = "E_SYNTAX";
        return parsed;
    }
    try {
        parsed.pairs = decode_pairs(vector<string>(parts.begin() + 1, parts.end()));
        for (const auto &entry : parsed.pairs) {
            if (!found->second.count(entry.first)) throw ParseError{"E_SYNTAX"};
        }
    } catch (const ParseError &exc) {
        parsed.pairs.clear();
        parsed.error = exc.code;
    }
    return parsed;
}

i64 engine::parse_int(const string &text, i64 low, i64 high) {
    if (text.empty() || !all_of(text.begin(), text.end(), [](unsigned char ch) { return isdigit(ch); })) {
        throw ParseError{"E_VALUE"};
    }
    try {
        i64 value = stoll(text);
        if (value < low || value > high) throw ParseError{"E_VALUE"};
        return value;
    } catch (const out_of_range &) {
        throw ParseError{"E_VALUE"};
    }
}

pair<int, int> engine::parse_window(const string &text) {
    size_t dash = text.find('-');
    if (dash == string::npos || text.find('-', dash + 1) != string::npos) throw ParseError{"E_VALUE"};
    int start = static_cast<int>(parse_int(text.substr(0, dash), 0, 1440));
    int end = static_cast<int>(parse_int(text.substr(dash + 1), 0, 1440));
    if (start >= end) throw ParseError{"E_VALUE"};
    return {start, end};
}

string engine::parse_enum(const string &text, const set<string> &choices) {
    if (!choices.count(text)) throw ParseError{"E_VALUE"};
    return text;
}

string engine::parse_title(const string &text) {
    if (text.size() < 1 || text.size() > 24) throw ParseError{"E_VALUE"};
    for (unsigned char ch : text) {
        if (!(isalnum(ch) || ch == '_' || ch == '-')) throw ParseError{"E_VALUE"};
    }
    return text;
}

void engine::require_keys(const map<string, string> &pairs, initializer_list<string> keys) {
    for (const string &key : keys) if (!pairs.count(key)) throw ParseError{"E_ARGS"};
}
