#include "common.hpp"
#include <sstream>
using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string part;
    while (stream >> part) { tokens.push_back(part); }
    return tokens;
}

bool engine::parse_integer(const string &text, i64 &value) {
    if (text.empty()) { return false; }
    size_t pos = 0;
    bool negative = false;
    if (text[pos] == '+' || text[pos] == '-') {
        negative = text[pos] == '-';
        pos += 1;
    }
    if (pos == text.size()) { return false; }
    i64 parsed = 0;
    for (; pos < text.size(); ++pos) {
        char digit = text[pos];
        if (digit < '0' || digit > '9') { return false; }
        int amount = digit - '0';
        if (parsed > (LLONG_MAX - amount) / 10) { return false; }
        parsed = parsed * 10 + amount;
    }
    value = negative ? -parsed : parsed;
    return true;
}

ParseResult engine::parse_kv(const vector<string> &tokens) {
    ParseResult result;
    result.ok = true;
    for (const string &token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos || at == 0) {
            result.ok = false; result.bad = token; return result;
        }
        string key = token.substr(0, at);
        if (result.fields.count(key) != 0) {
            result.ok = false; result.bad = token; return result;
        }
        result.fields[key] = token.substr(at + 1);
    }
    return result;
}

bool engine::field_int(const map<string, string> &fields, const string &key,
                       i64 fallback, i64 low, i64 high, i64 &out) {
    auto found = fields.find(key);
    if (found == fields.end()) { out = fallback; return true; }
    i64 parsed = 0;
    if (!parse_integer(found->second, parsed) || parsed < low || parsed > high) { return false; }
    out = parsed;
    return true;
}

string engine::reject_extra(const map<string, string> &fields,
                            initializer_list<string> allowed) {
    for (const auto &entry : fields) {
        bool known = false;
        for (const string &name : allowed) { if (entry.first == name) { known = true; } }
        if (!known) { return entry.first; }
    }
    return "";
}
