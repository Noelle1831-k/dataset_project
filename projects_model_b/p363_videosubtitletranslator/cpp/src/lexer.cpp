#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool is_name(const string& text) {
    if (text.empty() || text.size() > 12) return false;
    for (char ch : text) {
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_')) return false;
    }
    return true;
}

bool all_digits(const string& text) {
    if (text.empty()) return false;
    for (char ch : text) {
        if (ch < '0' || ch > '9') return false;
    }
    return true;
}

}  // namespace

Line engine::parse_line(const string& raw) {
    istringstream stream(raw);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    if (tokens.empty()) throw CommandError{Status::Syntax};
    Line line;
    line.verb = tokens[0];
    for (char& ch : line.verb) ch = static_cast<char>(toupper(ch));
    if (!is_name(line.verb)) throw CommandError{Status::Syntax};
    for (size_t idx = 1; idx < tokens.size(); ++idx) {
        const string& item = tokens[idx];
        size_t pos = item.find('=');
        if (pos == string::npos || pos == 0 || pos != item.rfind('=')) {
            throw CommandError{Status::Syntax};
        }
        string key = item.substr(0, pos);
        string value = item.substr(pos + 1);
        if (!is_name(key) || value.empty() || value.size() > 32 ||
            line.fields.has(key)) {
            throw CommandError{Status::Syntax};
        }
        line.fields.data[key] = value;
    }
    return line;
}

i64 engine::parse_int(const string& raw, i64 low, i64 high) {
    if (!all_digits(raw) || raw.size() > 12) throw CommandError{Status::Arg};
    i64 value = stoll(raw);
    if (value < low || value > high) throw CommandError{Status::Range};
    return value;
}

string engine::parse_word(const string& raw, size_t low_len, size_t high_len) {
    if (raw.size() < low_len || raw.size() > high_len) {
        throw CommandError{Status::Arg};
    }
    for (char ch : raw) {
        if (!(ch >= 'a' && ch <= 'z') && !(ch >= '0' && ch <= '9') && ch != '_') {
            throw CommandError{Status::Arg};
        }
    }
    return raw;
}

string engine::parse_enum(const string& raw,
                          const vector<string>& allowed) {
    for (const string& option : allowed) {
        if (raw == option) return raw;
    }
    throw CommandError{Status::Arg};
}

void engine::has_only(const Fields& fields,
                      const vector<string>& allowed) {
    for (const auto& pair : fields.data) {
        bool known = false;
        for (const string& key : allowed) {
            if (pair.first == key) {
                known = true;
                break;
            }
        }
        if (!known) throw CommandError{Status::Syntax};
    }
}

void engine::require_fields(const Fields& fields,
                            const vector<string>& names) {
    for (const string& name : names) {
        if (!fields.has(name)) throw CommandError{Status::Arg};
    }
}
