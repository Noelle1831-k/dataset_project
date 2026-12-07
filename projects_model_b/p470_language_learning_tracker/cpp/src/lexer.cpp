#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::split_line(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::is_id(const string &value) {
    if (value.size() < 1 || value.size() > 16) {
        return false;
    }
    for (char ch : value) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool engine::is_name(const string &value) {
    if (value.size() < 1 || value.size() > 24) {
        return false;
    }
    for (char ch : value) {
        unsigned char byte = static_cast<unsigned char>(ch);
        if (!isalnum(byte) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool engine::to_int(const string &value, i64 low, i64 high, i64 &out) {
    if (value.empty()) {
        return false;
    }
    size_t start = value[0] == '-' ? 1 : 0;
    if (start == value.size()) {
        return false;
    }
    for (size_t index = start; index < value.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(value[index]))) {
            return false;
        }
    }
    try {
        long long parsed = stoll(value);
        if (parsed < low || parsed > high) {
            return false;
        }
        out = static_cast<i64>(parsed);
        return true;
    } catch (const exception &) {
        return false;
    }
}

bool engine::decode_options(const vector<string> &tokens,
                            map<string, string> &options) {
    for (const string &token : tokens) {
        size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 == token.size()) {
            return false;
        }
        string key = token.substr(0, equals);
        if (options.find(key) != options.end()) {
            return false;
        }
        options[key] = token.substr(equals + 1);
    }
    return true;
}
