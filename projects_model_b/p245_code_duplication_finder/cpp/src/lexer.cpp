#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool key_in(const string &key, const vector<string> &keys) {
    for (const string &candidate : keys) {
        if (candidate == key) return true;
    }
    return false;
}

bool valid_name_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
           ch == '_' || ch == '.' || ch == '-';
}

bool valid_token_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
}

}  // namespace

vector<string> tokenize(const string &line) {
    vector<string> words;
    string current;
    for (char ch : line) {
        if (isspace(static_cast<unsigned char>(ch))) {
            if (!current.empty()) {
                words.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) words.push_back(current);
    return words;
}

i64 parse_int(const string &raw, i64 low, i64 high) {
    if (raw.empty() || raw.size() > 12) throw Fault{Status::BadArg};
    const size_t start = raw[0] == '-' ? 1 : 0;
    if (start == raw.size()) throw Fault{Status::BadArg};
    for (size_t index = start; index < raw.size(); ++index) {
        const char ch = raw[index];
        if (ch < '0' || ch > '9') throw Fault{Status::BadArg};
    }
    const i64 value = static_cast<i64>(strtoll(raw.c_str(), nullptr, 10));
    if (value < low || value > high) throw Fault{Status::Range};
    return value;
}

string parse_name(const string &raw) {
    if (raw.empty() || raw.size() > NAME_WIDTH) throw Fault{Status::BadArg};
    const char head = raw[0];
    const bool head_ok = (head >= 'a' && head <= 'z') ||
                         (head >= '0' && head <= '9');
    if (!head_ok) throw Fault{Status::BadArg};
    for (size_t index = 1; index < raw.size(); ++index) {
        if (!valid_name_char(raw[index])) throw Fault{Status::BadArg};
    }
    return raw;
}

vector<string> parse_tokens(const string &raw, int max_count) {
    if (raw.empty()) throw Fault{Status::Range};
    vector<string> parts;
    size_t start = 0;
    while (true) {
        const size_t comma = raw.find(',', start);
        const size_t width = comma == string::npos ? string::npos : comma - start;
        parts.push_back(raw.substr(start, width));
        if (comma == string::npos) break;
        start = comma + 1;
    }
    if (static_cast<int>(parts.size()) > max_count) throw Fault{Status::Range};
    for (const string &part : parts) {
        if (part.empty() || part.size() > 16) throw Fault{Status::BadArg};
        for (char ch : part) {
            if (!valid_token_char(ch)) throw Fault{Status::BadArg};
        }
    }
    return parts;
}

void read_pairs(const vector<string> &args, const vector<string> &allowed,
                const vector<string> &required,
                unordered_map<string, string> &fields) {
    fields.clear();
    for (const string &arg : args) {
        const size_t eq = arg.find('=');
        if (eq == string::npos) throw Fault{Status::Syntax};
        const string key = arg.substr(0, eq);
        const string value = arg.substr(eq + 1);
        if (!key_in(key, allowed)) throw Fault{Status::Syntax};
        if (fields.find(key) != fields.end()) throw Fault{Status::Syntax};
        fields[key] = value;
    }
    for (const string &key : required) {
        if (fields.find(key) == fields.end()) throw Fault{Status::Syntax};
    }
}

i64 parse_optional(const unordered_map<string, string> &fields,
                   const string &key, i64 fallback, i64 low, i64 high) {
    const auto found = fields.find(key);
    if (found == fields.end()) return fallback;
    return parse_int(found->second, low, high);
}

}  // namespace engine
