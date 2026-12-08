#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::parseI64(const string &text, i64 &value) {
    if (text.empty()) return false;
    size_t pos = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        pos = 1;
    } else if (text[0] == '+') {
        return false;
    }
    if (pos >= text.size()) return false;
    i64 magnitude = 0;
    for (; pos < text.size(); ++pos) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') return false;
        i64 digit = ch - '0';
        if (magnitude > (numeric_limits<i64>::max() - digit) / 10) return false;
        magnitude = magnitude * 10 + digit;
    }
    value = negative ? -magnitude : magnitude;
    return true;
}

bool engine::inRange(i64 value, i64 low, i64 high) {
    return value >= low && value <= high;
}

bool engine::validId(const string &text) {
    if (text.empty() || text.size() > 8) return false;
    for (char ch : text) {
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_' && ch != '-') return false;
    }
    return true;
}

bool engine::exactKeys(const map<string, string> &args, const vector<string> &required,
                       const vector<string> &optional) {
    set<string> allowed(required.begin(), required.end());
    allowed.insert(optional.begin(), optional.end());
    for (const string &key : required) {
        if (args.find(key) == args.end()) return false;
    }
    for (const auto &entry : args) {
        if (allowed.find(entry.first) == allowed.end()) return false;
    }
    return true;
}

bool engine::optionalInt(const map<string, string> &args, const string &key,
                         i64 low, i64 high, i64 &value, bool &present) {
    auto found = args.find(key);
    present = found != args.end();
    if (!present) return true;
    if (!parseI64(found->second, value)) return false;
    return inRange(value, low, high);
}

Lexed engine::lexLine(const string &line) {
    Lexed out;
    istringstream input(line);
    string first;
    if (!(input >> first)) {
        out.ok = false;
        out.code = "SYNTAX";
        return out;
    }
    for (char &ch : first) ch = static_cast<char>(std::toupper(ch));
    if (first.size() > 12) {
        out.ok = false;
        out.code = "SYNTAX";
        return out;
    }
    for (char ch : first) {
        if (ch < 'A' || ch > 'Z') {
            out.ok = false;
            out.code = "SYNTAX";
            return out;
        }
    }
    out.cmd = first;
    string token;
    while (input >> token) {
        size_t eq = token.find('=');
        if (eq == string::npos || eq == 0 || eq + 1 >= token.size() ||
            token.find('=', eq + 1) != string::npos) {
            out.ok = false;
            out.code = "SYNTAX";
            return out;
        }
        string key = token.substr(0, eq);
        string value = token.substr(eq + 1);
        if (key.size() > 24 || out.args.find(key) != out.args.end()) {
            out.ok = false;
            out.code = out.args.find(key) != out.args.end() ? "ARG" : "SYNTAX";
            return out;
        }
        out.args[key] = value;
    }
    return out;
}
