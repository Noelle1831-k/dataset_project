#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const vector<string> kCommands = {"INIT", "MOVE", "COLLECT", "UNDO",
                                  "STATE", "QUERY", "SCORE", "STATS"};

string trim_copy(const string &line) {
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && isspace(static_cast<unsigned char>(line[begin]))) {
        begin += 1;
    }
    while (end > begin && isspace(static_cast<unsigned char>(line[end - 1]))) {
        end -= 1;
    }
    return line.substr(begin, end - begin);
}

char upper_char(char ch) {
    return static_cast<char>(toupper(static_cast<unsigned char>(ch)));
}

}  // namespace

bool is_blank(const string &line) {
    return trim_copy(line).empty();
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    const string trimmed = trim_copy(line);
    size_t index = 0;
    while (index < trimmed.size()) {
        while (index < trimmed.size() &&
               isspace(static_cast<unsigned char>(trimmed[index]))) {
            index += 1;
        }
        const size_t start = index;
        while (index < trimmed.size() &&
               !isspace(static_cast<unsigned char>(trimmed[index]))) {
            index += 1;
        }
        if (index > start) {
            tokens.push_back(trimmed.substr(start, index - start));
        }
    }
    return tokens;
}

bool split_command(const vector<string> &tokens, string &command,
                   vector<string> &args) {
    args.clear();
    if (tokens.empty()) {
        command.clear();
        return false;
    }
    command = tokens.front();
    for (size_t i = 0; i < command.size(); ++i) {
        command[i] = upper_char(command[i]);
    }
    args.assign(tokens.begin() + 1, tokens.end());
    return true;
}

bool parse_keyvals(const vector<string> &args, KeyValues &kv) {
    kv.clear();
    for (size_t i = 0; i < args.size(); ++i) {
        const string &token = args[i];
        const size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 >= token.size()) {
            return false;
        }
        const string key = token.substr(0, at);
        const string raw = token.substr(at + 1);
        if (kv.find(key) != kv.end()) {
            return false;
        }
        kv[key] = raw;
    }
    return true;
}

bool parse_int(const string &raw, i64 low, i64 high, i64 &out) {
    size_t index = 0;
    bool negative = false;
    if (index < raw.size() && (raw[index] == '+' || raw[index] == '-')) {
        negative = raw[index] == '-';
        index += 1;
    }
    if (index >= raw.size()) {
        return false;
    }
    i64 value = 0;
    for (; index < raw.size(); ++index) {
        const char ch = raw[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        const i64 digit = static_cast<i64>(ch - '0');
        if (value > (LLONG_MAX - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool parse_choice(const string &raw, const vector<string> &allowed,
                  string &out) {
    for (size_t i = 0; i < allowed.size(); ++i) {
        const string &candidate = allowed[i];
        if (raw.size() != candidate.size()) {
            continue;
        }
        bool same = true;
        for (size_t j = 0; j < candidate.size(); ++j) {
            if (upper_char(raw[j]) != upper_char(candidate[j])) {
                same = false;
                break;
            }
        }
        if (same) {
            out = candidate;
            return true;
        }
    }
    return false;
}

bool has_key(const KeyValues &kv, const string &key) {
    return kv.find(key) != kv.end();
}

bool reject_unknown_keys(const KeyValues &kv,
                         const vector<string> &allowed) {
    for (KeyValues::const_iterator it = kv.begin(); it != kv.end(); ++it) {
        if (find(allowed.begin(), allowed.end(), it->first) == allowed.end()) {
            return true;
        }
    }
    return false;
}

bool is_exit_word(const string &word) {
    return word == "EXIT" || word == "QUIT";
}

bool is_command(const string &word) {
    return find(kCommands.begin(), kCommands.end(), word) != kCommands.end();
}

}  // namespace engine
