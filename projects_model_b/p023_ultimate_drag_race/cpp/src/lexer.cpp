#include "common.hpp"

using namespace std;
using namespace engine;

static bool validKey(const string& text) {
    if (text.empty() || !islower(static_cast<unsigned char>(text[0]))) {
        return false;
    }
    for (char ch : text) {
        unsigned char u = static_cast<unsigned char>(ch);
        if (!islower(u) && !isdigit(u) && ch != '_') {
            return false;
        }
    }
    return true;
}

static bool validValue(const string& text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        unsigned char u = static_cast<unsigned char>(ch);
        if (!islower(u) && !isdigit(u) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

vector<string> engine::tokenize(const string& line) {
    vector<string> tokens;
    string current;
    for (char ch : line) {
        if (isspace(static_cast<unsigned char>(ch))) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

ParseResult engine::parseFields(const vector<string>& tokens) {
    ParseResult result;
    for (const string& token : tokens) {
        size_t eq = token.find('=');
        if (eq == string::npos || token.find('=', eq + 1) != string::npos) {
            result.error = "SYNTAX";
            return result;
        }
        string key = token.substr(0, eq);
        string raw = token.substr(eq + 1);
        if (!validKey(key) || !validValue(raw)) {
            result.error = "SYNTAX";
            return result;
        }
        if (result.fields.has(key)) {
            result.error = "SYNTAX";
            return result;
        }
        result.fields.values[key] = raw;
    }
    result.ok = true;
    return result;
}

bool engine::decodeInt(const string& raw, i64 low, i64 high, i64& out) {
    if (raw.empty() || raw.size() > 9) {
        return false;
    }
    i64 value = 0;
    for (char ch : raw) {
        unsigned char u = static_cast<unsigned char>(ch);
        if (!isdigit(u)) {
            return false;
        }
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool engine::decodeId(const string& raw, string& out) {
    if (raw.empty() || raw.size() > 8) {
        return false;
    }
    for (char ch : raw) {
        unsigned char u = static_cast<unsigned char>(ch);
        if (!islower(u) && !isdigit(u) && ch != '_') {
            return false;
        }
    }
    out = raw;
    return true;
}

bool engine::exactKeys(const FieldSet& fields,
               const vector<string>& required,
               const vector<string>& optional,
               string& error) {
    for (const string& key : required) {
        if (!fields.has(key)) {
            error = "SYNTAX";
            return false;
        }
    }
    for (const auto& entry : fields.values) {
        bool allowed = false;
        for (const string& key : required) {
            if (key == entry.first) {
                allowed = true;
                break;
            }
        }
        for (const string& key : optional) {
            if (!allowed && key == entry.first) {
                allowed = true;
            }
        }
        if (!allowed) {
            error = "SYNTAX";
            return false;
        }
    }
    return true;
}
