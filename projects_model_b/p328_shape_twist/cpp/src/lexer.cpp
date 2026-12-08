#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    size_t at = 0;
    while (at < line.size()) {
        while (at < line.size() && isspace(static_cast<unsigned char>(line[at]))) {
            ++at;
        }
        if (at >= line.size()) {
            break;
        }
        size_t end = at;
        while (end < line.size() && !isspace(static_cast<unsigned char>(line[end]))) {
            ++end;
        }
        tokens.push_back(line.substr(at, end - at));
        at = end;
    }
    return tokens;
}

bool engine::decodePairs(const vector<string> &tokens, Pairs &pairs) {
    pairs.clear();
    for (const string &token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 == token.size()) {
            return false;
        }
        string key = token.substr(0, at);
        string value = token.substr(at + 1);
        for (char ch : key) {
            if (isupper(static_cast<unsigned char>(ch))) {
                return false;
            }
        }
        if (pairs.find(key) != pairs.end()) {
            return false;
        }
        pairs[key] = value;
    }
    return true;
}

Status engine::parseInt(const string &value, int low, int high, int &out) {
    if (value.empty()) {
        return Status::BadArg;
    }
    size_t start = value[0] == '-' ? 1 : 0;
    if (start >= value.size()) {
        return Status::BadArg;
    }
    for (size_t index = start; index < value.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(value[index]))) {
            return Status::BadArg;
        }
    }
    long long number = 0;
    try {
        number = stoll(value);
    } catch (...) {
        return Status::BadArg;
    }
    if (number < INT_MIN || number > INT_MAX) {
        return Status::BadArg;
    }
    if (number < low || number > high) {
        return Status::BadArg;
    }
    out = static_cast<int>(number);
    return Status::Ok;
}

Status engine::parseId(const string &value, string &out) {
    if (value.empty() || value.size() > 12) {
        return Status::BadArg;
    }
    for (char ch : value) {
        bool valid = (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!valid) {
            return Status::BadArg;
        }
    }
    out = value;
    return Status::Ok;
}
