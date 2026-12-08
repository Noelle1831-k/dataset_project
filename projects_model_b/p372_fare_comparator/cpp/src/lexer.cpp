#include "common.hpp"
using namespace std;
namespace engine {

bool validId(const std::string &value, size_t limit) {
    if (value.empty() || value.size() > limit) return false;
    for (char ch : value) {
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') return false;
    }
    return true;
}

string parseLine(const string &line, Args &args) {
    istringstream input(line);
    vector<string> parts;
    string token;
    while (input >> token) parts.push_back(token);
    if (parts.empty()) return "";
    string command = parts[0];
    for (char ch : command) {
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        if (!letter) throw Error{"BAD_SYNTAX"};
    }
    for (char &ch : command) ch = static_cast<char>(toupper(ch));
    for (size_t i = 1; i < parts.size(); ++i) {
        size_t at = parts[i].find('=');
        if (at == string::npos || at == 0 || at + 1 == parts[i].size()) {
            throw Error{"BAD_SYNTAX"};
        }
        string key = parts[i].substr(0, at);
        string value = parts[i].substr(at + 1);
        for (char ch : key) {
            bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
            ok = ok || (ch >= '0' && ch <= '9') || ch == '_';
            if (!ok) throw Error{"BAD_SYNTAX"};
        }
        if (args.count(key) != 0) throw Error{"BAD_SYNTAX"};
        args[key] = value;
    }
    return command;
}

void requireKeys(const Args &args, const vector<string> &keys) {
    if (args.size() != keys.size()) throw Error{"BAD_SYNTAX"};
    for (const string &key : keys) {
        if (args.count(key) == 0) throw Error{"BAD_SYNTAX"};
    }
}

i64 intField(const Args &args, const string &key, i64 low, i64 high) {
    auto found = args.find(key);
    if (found == args.end()) throw Error{"BAD_VALUE"};
    string raw = found->second;
    bool negative = !raw.empty() && raw[0] == '-';
    size_t start = negative ? 1 : 0;
    if (start == raw.size()) throw Error{"BAD_VALUE"};
    i64 value = 0;
    for (size_t i = start; i < raw.size(); ++i) {
        char ch = raw[i];
        if (ch < '0' || ch > '9') throw Error{"BAD_VALUE"};
        if (value > (numeric_limits<i64>::max() - 9) / 10) {
            throw Error{"BAD_VALUE"};
        }
        value = value * 10 + (ch - '0');
    }
    if (negative) value = -value;
    if (value < low || value > high) throw Error{"BAD_VALUE"};
    return value;
}

string textField(const Args &args, const string &key, size_t limit) {
    auto found = args.find(key);
    if (found == args.end() || !validId(found->second, limit)) {
        throw Error{"BAD_VALUE"};
    }
    return found->second;
}
}  // namespace engine
