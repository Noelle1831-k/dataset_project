#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine::lexer {
static bool digit(char ch) {
    return ch >= '0' && ch <= '9';
}

vector<string> tokenize(const string &line) {
    vector<string> parts;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        parts.push_back(line.substr(start, index - start));
    }
    return parts;
}

bool parse_pairs(const vector<string> &parts, map<string, string> &args) {
    for (const string &token : parts) {
        size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 >= token.size() ||
            token.find('=', at + 1) != string::npos) {
            return false;
        }
        string key = token.substr(0, at);
        if (args.count(key) != 0) {
            return false;
        }
        args[key] = token.substr(at + 1);
    }
    return true;
}

bool parse_int(const string &value, i64 &out) {
    if (value.empty() || value.size() > 9) {
        return false;
    }
    i64 number = 0;
    for (char ch : value) {
        if (!digit(ch)) {
            return false;
        }
        number = number * 10 + (ch - '0');
    }
    if (number > MAX_INT) {
        return false;
    }
    out = number;
    return true;
}

bool parse_name(const string &value) {
    if (value.empty() || value.size() > 16) {
        return false;
    }
    char first = value[0];
    if (!((first >= 'a' && first <= 'z') || digit(first))) {
        return false;
    }
    for (size_t index = 1; index < value.size(); ++index) {
        char ch = value[index];
        if (!((ch >= 'a' && ch <= 'z') || digit(ch) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool parse_terrain(const string &value) {
    return value == "plain" || value == "forest" ||
           value == "hills" || value == "marsh";
}

bool parse_sort(const string &value) {
    return value == "id" || value == "troops" ||
           value == "terrain" || value == "realm";
}

bool parse_status(const string &value) {
    return value == "home" || value == "destroyed";
}

bool accepts(const map<string, string> &args, const vector<string> &allowed,
             const vector<string> &required) {
    for (const string &key : required) {
        if (args.count(key) == 0) {
            return false;
        }
    }
    for (const auto &pair : args) {
        if (find(allowed.begin(), allowed.end(), pair.first) == allowed.end()) {
            return false;
        }
    }
    return true;
}
}
