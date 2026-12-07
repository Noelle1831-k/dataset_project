#include "common.hpp"

namespace engine {

using namespace std;

Line parse_line(const std::string &raw) {
    Line line;
    size_t first = raw.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        line.blank = true;
        return line;
    }
    size_t last = raw.find_last_not_of(" \t\r\n");
    string text = raw.substr(first, last - first + 1);
    if (text.size() > 240) {
        throw Fault("SYNTAX");
    }
    istringstream stream(text);
    vector<string> words;
    string word;
    while (stream >> word) {
        words.push_back(word);
    }
    if (words.size() > 12 || words[0].empty()) {
        throw Fault("SYNTAX");
    }
    for (char ch : words[0]) {
        if (ch < 'A' || ch > 'Z') {
            throw Fault("SYNTAX");
        }
    }
    line.command = words[0];
    for (size_t index = 1; index < words.size(); ++index) {
        size_t cut = words[index].find('=');
        if (cut == string::npos || cut == 0 || cut + 1 == words[index].size()) {
            throw Fault("SYNTAX");
        }
        string key = words[index].substr(0, cut);
        string value = words[index].substr(cut + 1);
        for (char ch : key) {
            if (!((ch >= 'a' && ch <= 'z') || ch == '_')) {
                throw Fault("SYNTAX");
            }
        }
        if (line.args.count(key) != 0) {
            throw Fault("SYNTAX");
        }
        line.args[key] = value;
    }
    return line;
}

i64 parse_i64(const string &raw) {
    size_t start = 0;
    bool negative = false;
    if (!raw.empty() && raw[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= raw.size()) {
        throw Fault("ARG");
    }
    i64 value = 0;
    for (size_t index = start; index < raw.size(); ++index) {
        char ch = raw[index];
        if (ch < '0' || ch > '9') {
            throw Fault("ARG");
        }
        value = value * 10 + (ch - '0');
        if (value > 2147483647LL) {
            throw Fault("ARG");
        }
    }
    return negative ? -value : value;
}

i64 int_in(const string &raw, i64 low, i64 high) {
    i64 value = parse_i64(raw);
    if (value < low || value > high) {
        throw Fault("RANGE");
    }
    return value;
}

string token_in(const string &raw, size_t low, size_t high) {
    if (raw.size() < low || raw.size() > high) {
        throw Fault("ARG");
    }
    for (char ch : raw) {
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-')) {
            throw Fault("ARG");
        }
    }
    return raw;
}

void require_keys(const map<string, string> &args, const vector<string> &required,
                  const vector<string> &optional) {
    for (const auto &entry : args) {
        if (find(required.begin(), required.end(), entry.first) == required.end()
            && find(optional.begin(), optional.end(), entry.first) == optional.end()) {
            throw Fault("SYNTAX");
        }
    }
    for (const string &key : required) {
        if (args.count(key) == 0) {
            throw Fault("ARG");
        }
    }
}

} // namespace engine
