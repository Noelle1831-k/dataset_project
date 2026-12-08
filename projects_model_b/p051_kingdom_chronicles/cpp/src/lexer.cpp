#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool is_space_char(char ch) {
    return std::isspace(static_cast<unsigned char>(ch)) != 0;
}

bool is_word_char(char ch) {
    return std::isalnum(static_cast<unsigned char>(ch)) != 0 || ch == '_';
}

string lower_ascii(const string &text) {
    string out = text;
    for (char &ch : out) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return out;
}

}  // namespace

vector<string> split_line(const string &line) {
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && is_space_char(line[begin])) {
        begin += 1;
    }
    while (end > begin && is_space_char(line[end - 1])) {
        end -= 1;
    }
    vector<string> tokens;
    string current;
    for (size_t index = begin; index < end; index += 1) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
            continue;
        }
        current.push_back(ch);
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool is_command_word(const string &token) {
    if (token.empty()) {
        return false;
    }
    for (char ch : token) {
        if (std::isalpha(static_cast<unsigned char>(ch)) == 0) {
            return false;
        }
    }
    return true;
}

vector<pair<string, string>> split_pairs(const vector<string> &tokens) {
    vector<pair<string, string>> pairs;
    for (const string &token : tokens) {
        size_t mark = token.find('=');
        if (mark == string::npos || token.find('=', mark + 1) != string::npos) {
            throw EngineError("SYNTAX");
        }
        string key = token.substr(0, mark);
        string value = token.substr(mark + 1);
        if (key.empty() || value.empty()) {
            throw EngineError("SYNTAX");
        }
        pairs.push_back(make_pair(key, value));
    }
    return pairs;
}

map<string, string> pair_map(const vector<pair<string, string>> &pairs) {
    map<string, string> mapping;
    for (const auto &pair : pairs) {
        if (mapping.find(pair.first) != mapping.end()) {
            throw EngineError("SYNTAX");
        }
        mapping[pair.first] = pair.second;
    }
    return mapping;
}

void require_keys(const map<string, string> &mapping, const vector<string> &required,
                  const vector<string> &allowed) {
    for (const auto &entry : mapping) {
        bool known = false;
        for (const string &key : allowed) {
            if (entry.first == key) {
                known = true;
                break;
            }
        }
        if (!known) {
            throw EngineError("SYNTAX");
        }
    }
    for (const string &key : required) {
        if (mapping.find(key) == mapping.end()) {
            throw EngineError("ARG");
        }
    }
}

i64 decode_int(const string &text, i64 low, i64 high, const string &code) {
    size_t start = 0;
    bool negative = false;
    if (!text.empty() && (text[0] == '-' || text[0] == '+')) {
        negative = text[0] == '-';
        start = 1;
    }
    if (start >= text.size()) {
        throw EngineError("SYNTAX");
    }
    i64 magnitude = 0;
    bool overflow = false;
    for (size_t index = start; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            throw EngineError("SYNTAX");
        }
        if (!overflow) {
            magnitude = magnitude * 10 + static_cast<i64>(ch - '0');
            if (magnitude > 1000000000000000LL) {
                overflow = true;
            }
        }
    }
    if (overflow) {
        throw EngineError(code);
    }
    i64 value = negative ? -magnitude : magnitude;
    if (value < low || value > high) {
        throw EngineError(code);
    }
    return value;
}

string decode_id(const string &text) {
    if (text.empty() || text.size() > 15) {
        throw EngineError("SYNTAX");
    }
    for (char ch : text) {
        if (!is_word_char(ch)) {
            throw EngineError("SYNTAX");
        }
    }
    return lower_ascii(text);
}

string decode_house(const string &text) {
    if (text.empty() || text.size() > 12) {
        throw EngineError("SYNTAX");
    }
    for (char ch : text) {
        if (!is_word_char(ch)) {
            throw EngineError("SYNTAX");
        }
    }
    return text;
}

string decode_asset(const string &text) {
    if (text.empty() || text.size() > 15) {
        throw EngineError("SYNTAX");
    }
    for (char ch : text) {
        if (!is_word_char(ch)) {
            throw EngineError("SYNTAX");
        }
    }
    return lower_ascii(text);
}

}  // namespace engine
