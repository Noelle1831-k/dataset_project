#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    vector<string> parts;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    if (parts.empty()) {
        return parts;
    }
    for (char &ch : parts[0]) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return parts;
}

bool engine::decode_int(const string &text, i64 &out) {
    if (text.empty()) {
        return false;
    }
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start >= text.size() || text.size() - start > 10) {
        return false;
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            return false;
        }
    }
    i64 value = 0;
    for (size_t index = start; index < text.size(); ++index) {
        value = value * 10 + (text[index] - '0');
    }
    if (text[0] == '-') {
        value = -value;
    }
    const i64 maximum = 2147483647LL;
    if (value < -maximum || value > maximum) {
        return false;
    }
    out = value;
    return true;
}

Status engine::split_pairs(const vector<string> &tokens,
                           const set<string> &allowed,
                           map<string, string> &pairs,
                           string &error) {
    for (const string &token : tokens) {
        size_t equals = token.find('=');
        if (equals == string::npos || token.find('=', equals + 1) != string::npos) {
            error = "SYNTAX";
            return Status::BadArg;
        }
        string key = token.substr(0, equals);
        string raw = token.substr(equals + 1);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (key.empty() || raw.empty()) {
            error = "SYNTAX";
            return Status::BadArg;
        }
        for (char ch : key) {
            if (!isalpha(static_cast<unsigned char>(ch))) {
                error = "SYNTAX";
                return Status::BadArg;
            }
        }
        if (allowed.count(key) == 0) {
            error = "ARG";
            return Status::BadArg;
        }
        if (pairs.count(key) != 0) {
            error = "SYNTAX";
            return Status::BadArg;
        }
        pairs[key] = raw;
    }
    error.clear();
    return Status::Ok;
}

Status engine::decode_args(const vector<string> &tokens,
                           const set<string> &allowed,
                           map<string, i64> &values,
                           string &error) {
    map<string, string> pairs;
    Status status = split_pairs(tokens, allowed, pairs, error);
    if (status != Status::Ok) {
        return status;
    }
    for (const auto &entry : pairs) {
        i64 number = 0;
        if (!decode_int(entry.second, number)) {
            error = "ARG";
            return Status::BadArg;
        }
        values[entry.first] = number;
    }
    return Status::Ok;
}
