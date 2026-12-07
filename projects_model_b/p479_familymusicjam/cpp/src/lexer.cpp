#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const map<string, vector<string>> &allowedTable() {
    static const map<string, vector<string>> kTable = {
        {"REGISTER", {"id", "member", "instrument", "tempo", "bars", "level"}},
        {"UPDATE", {"id", "field", "value"}},
        {"REMOVE", {"id"}},
        {"ROLLBACK", {"n"}},
        {"FILTER", {"instrument", "minlevel", "maxtempo", "sort"}},
        {"LEADERBOARD", {"k"}},
        {"INSPECT", {"id"}},
    };
    return kTable;
}

const map<string, vector<string>> &requiredTable() {
    static const map<string, vector<string>> kTable = {
        {"REGISTER", {"id", "member", "instrument", "tempo", "bars", "level"}},
        {"UPDATE", {"id", "field", "value"}},
        {"REMOVE", {"id"}},
        {"ROLLBACK", {"n"}},
        {"FILTER", {"instrument"}},
        {"LEADERBOARD", {"k"}},
        {"INSPECT", {"id"}},
    };
    return kTable;
}

const vector<string> &emptyKeys() {
    static const vector<string> kEmpty;
    return kEmpty;
}

const vector<string> &lookupTable(const map<string, vector<string>> &table,
                                 const string &cmd) {
    auto probe = table.find(cmd);
    if (probe == table.end()) {
        return emptyKeys();
    }
    return probe->second;
}

}  // namespace

namespace engine {

bool Args::has(const string &key) const {
    for (const auto &item : items) {
        if (item.first == key) {
            return true;
        }
    }
    return false;
}

string Args::get(const string &key, const string &fallback) const {
    for (const auto &item : items) {
        if (item.first == key) {
            return item.second;
        }
    }
    return fallback;
}

string toUpper(const string &text) {
    string result;
    result.reserve(text.size());
    for (char ch : text) {
        result.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    return result;
}

string toLower(const string &text) {
    string result;
    result.reserve(text.size());
    for (char ch : text) {
        result.push_back(static_cast<char>(tolower(static_cast<unsigned char>(ch))));
    }
    return result;
}

string statusCode(Status status) {
    switch (status) {
        case Status::Syntax:
            return "SYNTAX";
        case Status::BadArg:
            return "BAD_ARG";
        case Status::NotFound:
            return "NOT_FOUND";
        case Status::Empty:
            return "EMPTY";
        case Status::Duplicate:
            return "DUPLICATE";
        case Status::NoHistory:
            return "NO_HISTORY";
        case Status::UnknownCmd:
            return "UNKNOWN_CMD";
        default:
            return "OK";
    }
}

bool isName(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        const bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                           (ch >= '0' && ch <= '9');
        if (!alnum && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool toInt(const string &raw, i64 low, i64 high, i64 &out) {
    size_t start = 0;
    bool negative = false;
    if (!raw.empty() && (raw[0] == '+' || raw[0] == '-')) {
        negative = raw[0] == '-';
        start = 1;
    }
    const size_t digits = raw.size() - start;
    if (digits == 0 || digits > 10) {
        return false;
    }
    i64 value = 0;
    for (size_t i = start; i < raw.size(); ++i) {
        if (raw[i] < '0' || raw[i] > '9') {
            return false;
        }
        value = value * 10 + static_cast<i64>(raw[i] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < -kMaxAbs || value > kMaxAbs) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool splitLine(const string &line, string &cmd, vector<string> &tokens, Status &err) {
    vector<string> words;
    string current;
    for (char ch : line) {
        if (isspace(static_cast<unsigned char>(ch))) {
            if (!current.empty()) {
                words.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        words.push_back(current);
    }
    tokens.clear();
    cmd.clear();
    if (words.empty()) {
        err = Status::Ok;
        return false;
    }
    if (words[0].find('=') != string::npos) {
        err = Status::Syntax;
        return false;
    }
    cmd = toUpper(words[0]);
    tokens.assign(words.begin() + 1, words.end());
    err = Status::Ok;
    return true;
}

bool decodeArgs(const vector<string> &tokens, const vector<string> &allowed,
                const vector<string> &required, Args &args, Status &err) {
    args.items.clear();
    for (const string &token : tokens) {
        const size_t equals = token.find('=');
        if (equals == string::npos) {
            err = Status::Syntax;
            return false;
        }
        const string key = toLower(token.substr(0, equals));
        const string raw = token.substr(equals + 1);
        if (key.empty() || raw.empty()) {
            err = Status::BadArg;
            return false;
        }
        for (const auto &item : args.items) {
            if (item.first == key) {
                err = Status::Syntax;
                return false;
            }
        }
        if (find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            err = Status::BadArg;
            return false;
        }
        args.items.push_back(make_pair(key, raw));
    }
    for (const string &key : required) {
        if (!args.has(key)) {
            err = Status::BadArg;
            return false;
        }
    }
    return true;
}

bool knownCommand(const string &cmd) {
    static const vector<string> kNames = {
        "REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER",
        "LEADERBOARD", "REPORT", "INSPECT", "EXIT", "QUIT",
    };
    return find(kNames.begin(), kNames.end(), cmd) != kNames.end();
}

const vector<string> &allowedKeys(const string &cmd) {
    return lookupTable(allowedTable(), cmd);
}

const vector<string> &requiredKeys(const string &cmd) {
    return lookupTable(requiredTable(), cmd);
}

}  // namespace engine
