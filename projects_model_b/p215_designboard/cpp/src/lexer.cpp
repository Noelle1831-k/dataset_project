#include "common.hpp"

#include <sstream>

namespace engine {

namespace {

bool is_ascii_alnum(char ch) {
    return (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= 'a' && ch <= 'z');
}

bool is_id_char(char ch) {
    return is_ascii_alnum(ch) || ch == '_' || ch == '-';
}

bool is_note_char(char ch) {
    return is_ascii_alnum(ch) || ch == '_' || ch == '-' || ch == '.';
}

}  // namespace

string trim_copy(const string& text) {
    std::size_t begin = 0;
    std::size_t end = text.size();
    while (begin < end && std::isspace(static_cast<unsigned char>(text[begin]))) {
        begin += 1;
    }
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

bool tokenize(const string& line, string& cmd, map<string, string>& pairs) {
    const string text = trim_copy(line);
    if (text.empty()) {
        return false;
    }
    if (text.size() > 2048) {
        throw Failure("SYNTAX");
    }
    std::istringstream stream(text);
    string word;
    stream >> word;
    cmd = word;
    for (char& ch : cmd) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    if (cmd.empty() || cmd.size() > 16) {
        throw Failure("SYNTAX");
    }
    for (char ch : cmd) {
        if (ch < 'A' || ch > 'Z') {
            throw Failure("SYNTAX");
        }
    }
    pairs.clear();
    while (stream >> word) {
        const std::size_t eq = word.find('=');
        if (eq == string::npos || eq == 0 || eq + 1 == word.size()) {
            throw Failure("SYNTAX");
        }
        const string key = word.substr(0, eq);
        const string value = word.substr(eq + 1);
        if (value.size() > static_cast<std::size_t>(kMaxToken)) {
            throw Failure("SYNTAX");
        }
        if (pairs.find(key) != pairs.end()) {
            throw Failure("SYNTAX");
        }
        pairs[key] = value;
    }
    return true;
}

i64 decode_int(const string& text, i64 lo, i64 hi) {
    std::size_t start = 0;
    if (!text.empty() && (text[0] == '+' || text[0] == '-')) {
        start = 1;
    }
    if (start >= text.size() || text.size() - start > 9) {
        throw Failure("BAD_NUM");
    }
    i64 value = 0;
    for (std::size_t index = start; index < text.size(); ++index) {
        const char ch = text[index];
        if (ch < '0' || ch > '9') {
            throw Failure("BAD_NUM");
        }
        value = value * 10 + (ch - '0');
    }
    if (text[0] == '-') {
        value = -value;
    }
    if (value < lo || value > hi) {
        throw Failure("BAD_NUM");
    }
    return value;
}

void decode_ints(const string& text, int count, vector<i64>& out) {
    out.clear();
    std::size_t begin = 0;
    while (true) {
        const std::size_t comma = text.find(',', begin);
        const string part = comma == string::npos
            ? text.substr(begin) : text.substr(begin, comma - begin);
        if (part.empty()) {
            throw Failure("BAD_ARG");
        }
        out.push_back(decode_int(part));
        if (comma == string::npos) {
            break;
        }
        begin = comma + 1;
    }
    if (static_cast<int>(out.size()) != count) {
        throw Failure("BAD_ARG");
    }
}

string decode_id(const string& text) {
    if (text.empty() || text.size() > static_cast<std::size_t>(kMaxId)) {
        throw Failure("BAD_ARG");
    }
    for (char ch : text) {
        if (!is_id_char(ch)) {
            throw Failure("BAD_ARG");
        }
    }
    return text;
}

string decode_note(const string& text) {
    if (text.empty() || text.size() > static_cast<std::size_t>(kMaxNote)) {
        throw Failure("BAD_ARG");
    }
    for (char ch : text) {
        if (!is_note_char(ch)) {
            throw Failure("BAD_ARG");
        }
    }
    return text;
}

string decode_enum(const string& text, const vector<string>& allowed) {
    if (std::find(allowed.begin(), allowed.end(), text) == allowed.end()) {
        throw Failure("BAD_ARG");
    }
    return text;
}

bool has_key(const map<string, string>& pairs, const string& key) {
    return pairs.find(key) != pairs.end();
}

string require_key(const map<string, string>& pairs, const string& key) {
    const map<string, string>::const_iterator found = pairs.find(key);
    if (found == pairs.end()) {
        throw Failure("BAD_ARG");
    }
    return found->second;
}

void reject_extra(const map<string, string>& pairs, const vector<string>& allowed) {
    for (const pair<const string, string>& entry : pairs) {
        if (std::find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw Failure("BAD_ARG");
        }
    }
}

}  // namespace engine
