#include "common.hpp"

using namespace std;
using namespace engine;

Result engine::success(vector<string> lines) {
    Result result;
    result.status = Status::Ok;
    result.lines = std::move(lines);
    return result;
}

Result engine::failure(const string& code) {
    Status status = Status::BadArg;
    if (code == "NOT_FOUND") status = Status::NotFound;
    return failure(code, status);
}

Result engine::failure(const string& code, Status status) {
    Result result;
    result.status = status;
    result.code = code;
    return result;
}

string engine::upperOf(const string& raw) {
    string text = raw;
    for (char& ch : text) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return text;
}

string engine::trimOf(const string& raw) {
    size_t begin = 0;
    size_t end = raw.size();
    while (begin < end && isspace(static_cast<unsigned char>(raw[begin]))) ++begin;
    while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1]))) --end;
    return raw.substr(begin, end - begin);
}

bool engine::hasKey(const Args& args, const string& key) {
    return args.find(key) != args.end();
}

Status engine::parseLine(const string& raw, string* verb, Args* args, string* code) {
    string line = trimOf(raw);
    if (line.empty()) {
        *code = "EMPTY";
        return Status::Empty;
    }
    if (line.size() > 400) {
        *code = "TOO_LONG";
        return Status::BadArg;
    }
    vector<string> parts;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && isspace(static_cast<unsigned char>(line[pos]))) ++pos;
        size_t begin = pos;
        while (pos < line.size() && !isspace(static_cast<unsigned char>(line[pos]))) ++pos;
        if (begin < pos) parts.push_back(line.substr(begin, pos - begin));
    }
    *verb = upperOf(parts[0]);
    static const vector<string> verbs = {
        "INIT", "RECRUIT", "MARCH", "FORTIFY", "TICK", "ROLLBACK",
        "INSPECT", "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT",
    };
    if (find(verbs.begin(), verbs.end(), *verb) == verbs.end()) {
        *code = "UNKNOWN_CMD";
        return Status::BadArg;
    }
    args->clear();
    for (size_t index = 1; index < parts.size(); ++index) {
        const string& token = parts[index];
        size_t eq = token.find('=');
        if (eq == string::npos) {
            *code = "BAD_TOKEN";
            return Status::BadArg;
        }
        string key = token.substr(0, eq);
        string value = token.substr(eq + 1);
        if (key.empty() || value.empty()) {
            *code = "BAD_ARG";
            return Status::BadArg;
        }
        if (args->count(key) > 0) {
            *code = "DUP_KEY";
            return Status::BadArg;
        }
        if (args->size() >= 8) {
            *code = "TOO_MANY_ARGS";
            return Status::BadArg;
        }
        (*args)[key] = value;
    }
    *code = "";
    return Status::Ok;
}

string engine::idArg(const Args& args, const string& key, string* code) {
    if (!hasKey(args, key)) {
        *code = "MISSING_ARG";
        return "";
    }
    *code = "";
    return upperOf(args.at(key));
}

bool engine::intArg(const Args& args, const string& key, i64 low, i64 high,
                    i64* out, string* code) {
    if (!hasKey(args, key)) {
        *code = "MISSING_ARG";
        return false;
    }
    const string& raw = args.at(key);
    size_t start = 0;
    if (!raw.empty() && (raw[0] == '+' || raw[0] == '-')) start = 1;
    if (raw.empty() || start >= raw.size()) {
        *code = "BAD_ARG";
        return false;
    }
    for (size_t index = start; index < raw.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(raw[index]))) {
            *code = "BAD_ARG";
            return false;
        }
    }
    if (raw.size() - start > 12) {
        *code = "BAD_ARG";
        return false;
    }
    i64 value = 0;
    for (size_t index = start; index < raw.size(); ++index) {
        value = value * 10 + static_cast<i64>(raw[index] - '0');
    }
    if (raw[0] == '-') value = -value;
    if (value < low || value > high) {
        *code = "BAD_ARG";
        return false;
    }
    *out = value;
    *code = "";
    return true;
}

bool engine::tokenArg(const Args& args, const string& key,
                      const vector<string>& allowed, string* out, string* code) {
    if (!hasKey(args, key)) {
        *code = "MISSING_ARG";
        return false;
    }
    string value = upperOf(args.at(key));
    if (find(allowed.begin(), allowed.end(), value) == allowed.end()) {
        *code = "BAD_ARG";
        return false;
    }
    *out = value;
    *code = "";
    return true;
}
