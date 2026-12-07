#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

vector<string> split_words(const string &line) {
    vector<string> words;
    string current;
    for (char ch : line) {
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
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
    return words;
}

bool parse_integer(const string &text, i64 &out) {
    if (text.empty() || text.size() > 9) {
        return false;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size()) {
        return false;
    }
    i64 value = 0;
    for (size_t index = start; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    out = text[0] == '-' ? -value : value;
    return true;
}

bool decode_id(const string &text, string &out) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (char ch : text) {
        bool legal = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!legal) {
            return false;
        }
    }
    out = text;
    return true;
}

Decoded decode_line(const string &line) {
    Decoded decoded;
    vector<string> words = split_words(line);
    if (words.empty()) {
        decoded.error = "EMPTY";
        return decoded;
    }
    const string &head = words[0];
    if (head == "EXIT" || head == "QUIT") {
        decoded.command = "EXIT";
        return decoded;
    }
    bool known = head == "REGISTER" || head == "FEED" || head == "ENHANCE"
        || head == "METRICS" || head == "FILTER" || head == "ROLLBACK"
        || head == "INSPECT";
    if (!known) {
        decoded.error = "UNKNOWN_CMD";
        return decoded;
    }
    decoded.command = head;
    for (size_t index = 1; index < words.size(); ++index) {
        const string &part = words[index];
        size_t equals = part.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 >= part.size()) {
            decoded.args.clear();
            decoded.error = "SYNTAX";
            return decoded;
        }
        if (part.find('=', equals + 1) != string::npos) {
            decoded.args.clear();
            decoded.error = "SYNTAX";
            return decoded;
        }
        string key = part.substr(0, equals);
        string value = part.substr(equals + 1);
        if (decoded.args.count(key) != 0) {
            decoded.args.clear();
            decoded.error = "SYNTAX";
            return decoded;
        }
        decoded.args[key] = value;
    }
    return decoded;
}

}  // namespace engine
