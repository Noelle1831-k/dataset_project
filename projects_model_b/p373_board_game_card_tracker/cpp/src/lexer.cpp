#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool allowedChar(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

bool allDigits(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

bool knownKey(const string &key) {
    static const set<string> keys = {
        "id", "name", "folder", "tag", "cond", "minqty", "maxqty",
        "minvalue", "maxvalue", "sort", "order", "limit"};
    return keys.count(key) > 0;
}
}  // namespace

vector<string> engine::splitLine(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

string engine::decodeToken(const string &token, size_t limit) {
    if (token.empty() || token.size() > limit) {
        throw Failure{"ARG"};
    }
    for (char ch : token) {
        if (!allowedChar(ch)) {
            throw Failure{"ARG"};
        }
    }
    return token;
}

i64 engine::decodeInt(const string &token, i64 low, i64 high) {
    if (token.empty()) {
        throw Failure{"ARG"};
    }
    size_t start = (token[0] == '+' || token[0] == '-') ? 1 : 0;
    if (!allDigits(token.substr(start))) {
        throw Failure{"ARG"};
    }
    try {
        i64 value = stoll(token);
        if (value < low || value > high) {
            throw Failure{"RANGE"};
        }
        return value;
    } catch (const out_of_range &) {
        throw Failure{"RANGE"};
    }
}

map<string, string> engine::parseSearch(const vector<string> &tokens) {
    map<string, string> query;
    for (const string &token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos) {
            throw Failure{"SYNTAX"};
        }
        string key = token.substr(0, at);
        string value = token.substr(at + 1);
        if (!knownKey(key) || value.empty()) {
            throw Failure{"UNKNOWN"};
        }
        if (query.count(key) > 0) {
            throw Failure{"ARG"};
        }
        if (key == "sort" &&
            !set<string>{"id", "name", "value", "qty", "cond", "score"}.count(value)) {
            throw Failure{"ARG"};
        }
        if (key == "order" && !set<string>{"asc", "desc"}.count(value)) {
            throw Failure{"ARG"};
        }
        if (key == "limit") {
            decodeInt(value, 1, 100);
        } else if (key == "minqty" || key == "maxqty") {
            decodeInt(value, 1, 999);
        } else if (key == "minvalue" || key == "maxvalue") {
            decodeInt(value, 0, 10000);
        } else if (key == "id" || key == "name" || key == "folder" || key == "tag") {
            decodeToken(value);
        }
        query[key] = value;
    }
    i64 lowQty = query.count("minqty") ? stoll(query["minqty"]) : 1;
    i64 highQty = query.count("maxqty") ? stoll(query["maxqty"]) : 999;
    i64 lowValue = query.count("minvalue") ? stoll(query["minvalue"]) : 0;
    i64 highValue = query.count("maxvalue") ? stoll(query["maxvalue"]) : 9999;
    if (lowQty > highQty || lowValue > highValue) {
        throw Failure{"RANGE"};
    }
    return query;
}
