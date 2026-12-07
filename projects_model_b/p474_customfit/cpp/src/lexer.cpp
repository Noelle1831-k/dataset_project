#include "common.hpp"

using namespace std;

namespace engine {

string trim_text(const string &text) {
    const size_t first = text.find_first_not_of(" \t\r\n\f\v");
    if (first == string::npos) {
        return "";
    }
    const size_t last = text.find_last_not_of(" \t\r\n\f\v");
    return text.substr(first, last - first + 1);
}

ParsedLine parse_line(const string &text) {
    ParsedLine result;
    const string line = trim_text(text);
    if (line.empty()) {
        return result;
    }
    if (line.size() > 512) {
        result.kind = ParsedLine::Kind::Error;
        result.code = "SYNTAX";
        return result;
    }
    istringstream stream(line);
    string token;
    vector<string> tokens;
    while (stream >> token) {
        tokens.push_back(token);
    }
    result.command = tokens[0];
    for (char &ch : result.command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (char ch : result.command) {
        if (!isalpha(static_cast<unsigned char>(ch))) {
            result.kind = ParsedLine::Kind::Error;
            result.code = "SYNTAX";
            return result;
        }
    }
    for (size_t i = 1; i < tokens.size(); ++i) {
        const size_t at = tokens[i].find('=');
        if (at == string::npos || at == 0 || at != tokens[i].rfind('=') ||
            at + 1 == tokens[i].size()) {
            result.kind = ParsedLine::Kind::Error;
            result.code = "SYNTAX";
            return result;
        }
        string key = tokens[i].substr(0, at);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (result.args.find(key) != result.args.end()) {
            result.kind = ParsedLine::Kind::Error;
            result.code = "FIELD";
            return result;
        }
        result.args[key] = tokens[i].substr(at + 1);
    }
    result.kind = ParsedLine::Kind::Command;
    return result;
}

bool parse_int(const string &raw, i64 low, i64 high, i64 &value) {
    if (raw.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (raw[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start == raw.size()) {
        return false;
    }
    i64 magnitude = 0;
    for (size_t i = start; i < raw.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(raw[i]))) {
            return false;
        }
        const int digit = raw[i] - '0';
        if (magnitude > (LLONG_MAX - digit) / 10) {
            return false;
        }
        magnitude = magnitude * 10 + digit;
    }
    value = negative ? -magnitude : magnitude;
    return value >= low && value <= high;
}

bool parse_choice(const string &raw, const vector<string> &choices, string &value) {
    value = raw;
    for (char &ch : value) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return find(choices.begin(), choices.end(), value) != choices.end();
}

bool valid_id(const string &raw, size_t limit) {
    if (raw.empty() || raw.size() > limit) {
        return false;
    }
    for (char ch : raw) {
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_')) {
            return false;
        }
    }
    return true;
}
} // namespace engine
