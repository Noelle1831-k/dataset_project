#include "common.hpp"
using namespace std;
using namespace engine;

bool Args::has(const string &key) const {
    return fields.find(key) != fields.end();
}

bool engine::validName(const string &raw) {
    if (raw.empty() || raw.size() > 16) return false;
    for (char ch : raw) {
        unsigned char c = static_cast<unsigned char>(ch);
        if (!(isalnum(c) || c == '_' || c == '-')) return false;
    }
    return true;
}

int engine::parseInt(const string &raw, int low, int high, bool &ok) {
    ok = !raw.empty();
    i64 value = 0;
    for (char ch : raw) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            ok = false;
            break;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            ok = false;
            break;
        }
    }
    if (!ok || value < low || value > high) {
        ok = false;
        return 0;
    }
    return static_cast<int>(value);
}

bool engine::hasExactKeys(const Args &args, initializer_list<string_view> allowed) {
    if (args.fields.size() != allowed.size()) return false;
    for (string_view key : allowed) {
        if (!args.has(string(key))) return false;
    }
    return true;
}

Parsed engine::lexLine(const string &line) {
    Parsed parsed;
    istringstream input(line);
    vector<string> bits;
    string token;
    while (input >> token) bits.push_back(token);
    if (bits.empty()) return parsed;
    parsed.cmd = bits[0];
    for (char &ch : parsed.cmd) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (size_t i = 1; i < bits.size(); ++i) {
        size_t eq = bits[i].find('=');
        if (eq == string::npos || eq == 0 || eq + 1 == bits[i].size() || bits[i].find('=', eq + 1) != string::npos) {
            parsed.err = "SYNTAX";
            return parsed;
        }
        string key = bits[i].substr(0, eq);
        string value = bits[i].substr(eq + 1);
        if (parsed.args.has(key)) {
            parsed.err = "SYNTAX";
            return parsed;
        }
        parsed.args.fields[key] = value;
    }
    parsed.ok = true;
    return parsed;
}
