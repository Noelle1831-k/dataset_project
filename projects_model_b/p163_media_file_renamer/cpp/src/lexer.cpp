#include "common.hpp"
using namespace std;
using namespace engine;

string engine::statusText(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::Cmd: return "CMD";
        case Status::Syntax: return "SYNTAX";
        case Status::Arg: return "ARG";
        case Status::Num: return "NUM";
        case Status::Value: return "VALUE";
        case Status::Exists: return "EXISTS";
        case Status::NotFound: return "NOTFOUND";
        case Status::Empty: return "EMPTY";
    }
    return "ARG";
}

bool Fields::has(const string &key) const {
    return data.find(key) != data.end();
}

string Fields::get(const string &key) const {
    auto found = data.find(key);
    return found == data.end() ? string() : found->second;
}

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

FieldParse engine::parseFields(const vector<string> &tokens) {
    FieldParse result;
    for (const string &token : tokens) {
        size_t first = token.find('=');
        size_t last = token.rfind('=');
        if (first == string::npos || last != first || first == 0 ||
            first + 1 == token.size()) {
            result.error = Status::Syntax;
            return result;
        }
        string key = token.substr(0, first);
        string value = token.substr(first + 1);
        if (result.fields.has(key)) {
            result.error = Status::Arg;
            return result;
        }
        result.fields.data[key] = value;
    }
    return result;
}

Status engine::parseNumber(const string &raw, i64 low, i64 high, i64 &out) {
    if (raw.empty()) {
        return Status::Num;
    }
    bool negative = raw[0] == '-';
    string digits = negative ? raw.substr(1) : raw;
    if (digits.empty() || digits.size() > 12) {
        return Status::Num;
    }
    for (char digit : digits) {
        if (!isdigit(static_cast<unsigned char>(digit))) {
            return Status::Num;
        }
    }
    i64 value = 0;
    for (char digit : digits) {
        value = value * 10 + (digit - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return Status::Num;
    }
    out = value;
    return Status::Ok;
}

Status engine::parseEnum(const string &raw, const vector<string> &allowed,
                         string &out) {
    for (const string &candidate : allowed) {
        if (candidate == raw) {
            out = raw;
            return Status::Ok;
        }
    }
    return Status::Value;
}

bool engine::charsOk(const string &raw, const string &allowed) {
    for (char point : raw) {
        if (allowed.find(point) == string::npos) {
            return false;
        }
    }
    return true;
}

Status engine::parseId(const string &raw, string &out) {
    if (raw.empty() || raw.size() > 16 ||
        !charsOk(raw, "abcdefghijklmnopqrstuvwxyz0123456789_")) {
        return Status::Value;
    }
    out = raw;
    return Status::Ok;
}

Status engine::parseFolder(const string &raw, string &out) {
    if (raw.empty() || raw.size() > 30 || raw == "all" ||
        !charsOk(raw, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")) {
        return Status::Value;
    }
    out = raw;
    return Status::Ok;
}

Status engine::parseSize(const string &raw, i64 &out) {
    return parseNumber(raw, 0, 1000000000LL, out);
}
