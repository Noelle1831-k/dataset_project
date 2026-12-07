#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::parse_int_strict(const string& text, i64 low, i64 high, i64& out) {
    if (text.empty()) {
        return false;
    }
    i64 total = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > high) {
            return false;
        }
    }
    if (total < low) {
        return false;
    }
    out = total;
    return true;
}

bool engine::parse_slug(const string& text, string& out) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    if (text.front() < 'a' || text.front() > 'z') {
        return false;
    }
    for (char ch : text) {
        bool valid = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9');
        if (!valid && ch != '_' && ch != '-') {
            return false;
        }
    }
    out = text;
    return true;
}

bool engine::has_only_keys(const map<string, string>& values,
                           initializer_list<string> allowed) {
    for (const auto& entry : values) {
        bool known = false;
        for (const string& key : allowed) {
            if (entry.first == key) {
                known = true;
                break;
            }
        }
        if (!known) {
            return false;
        }
    }
    return true;
}

bool engine::parse_line(const string& line, Lexed& out) {
    const size_t first = line.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return false;
    }
    const size_t last = line.find_last_not_of(" \t\r\n");
    istringstream stream(line.substr(first, last - first + 1));
    string token;
    if (!(stream >> token)) {
        return false;
    }
    out = Lexed{};
    for (char& ch : token) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (!all_of(token.begin(), token.end(),
                [](unsigned char ch) { return isalpha(ch) != 0; })) {
        out.command = token;
        out.status = Status::Syntax;
        return true;
    }
    out.command = token;
    while (stream >> token) {
        const size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 >= token.size() ||
            token.find('=', equals + 1) != string::npos) {
            out.values.clear();
            out.status = Status::Syntax;
            return true;
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        for (char& ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        bool key_ok = !key.empty();
        for (char ch : key) {
            if (!(isalpha(static_cast<unsigned char>(ch)) || ch == '_')) {
                key_ok = false;
                break;
            }
        }
        if (!key_ok) {
            out.values.clear();
            out.status = Status::Syntax;
            return true;
        }
        if (out.values.count(key) != 0) {
            out.values.clear();
            out.status = Status::BadArg;
            return true;
        }
        out.values[key] = value;
    }
    return true;
}

bool engine::decode_skill(const map<string, string>& values, bool require_all,
                          DecodedSkill& out) {
    if (!has_only_keys(values, {"skill", "attr", "complexity", "progression"}) ||
        values.count("skill") == 0) {
        return false;
    }
    out = DecodedSkill{};
    if (!parse_slug(values.at("skill"), out.skill)) {
        return false;
    }
    auto attr_it = values.find("attr");
    if (attr_it != values.end()) {
        if (!parse_int_strict(attr_it->second, kAttrMin, kAttrMax, out.attr)) {
            return false;
        }
        out.has_attr = true;
    }
    auto complexity_it = values.find("complexity");
    if (complexity_it != values.end()) {
        if (!parse_int_strict(complexity_it->second, kComplexityMin,
                              kComplexityMax, out.complexity)) {
            return false;
        }
        out.has_complexity = true;
    }
    auto progression_it = values.find("progression");
    if (progression_it != values.end()) {
        if (!parse_int_strict(progression_it->second, kProgressionMin,
                              kProgressionMax, out.progression)) {
            return false;
        }
        out.has_progression = true;
    }
    if (require_all && !(out.has_attr && out.has_complexity && out.has_progression)) {
        return false;
    }
    if (!require_all && !(out.has_attr || out.has_complexity || out.has_progression)) {
        return false;
    }
    return true;
}
