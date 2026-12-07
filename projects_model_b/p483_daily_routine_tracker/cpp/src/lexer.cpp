#include "common.hpp"

#include <cctype>
#include <sstream>

using namespace std;

namespace engine {

static bool valid_key(const string &key) {
    if (key.empty() || !(isalpha(static_cast<unsigned char>(key[0])) || key[0] == '_')) {
        return false;
    }
    for (char ch : key) {
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_')) {
            return false;
        }
    }
    return true;
}

vector<string> tokenize_line(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

map<string, string> decode_arguments(const vector<string> &tokens) {
    if (tokens.size() > 17) {
        throw ProtocolError{"SYNTAX"};
    }
    map<string, string> args;
    for (const string &token : tokens) {
        size_t split = token.find('=');
        if (split == string::npos) {
            throw ProtocolError{"SYNTAX"};
        }
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        if (!valid_key(key)) {
            throw ProtocolError{"BAD_KEY"};
        }
        if (value.empty()) {
            throw ProtocolError{"BAD_VALUE"};
        }
        if (args.count(key) != 0) {
            throw ProtocolError{"DUPLICATE_ARG"};
        }
        args[key] = value;
    }
    return args;
}

i64 parse_integer(const string &raw, i64 low, i64 high) {
    if (raw.empty() || raw.size() > 10) {
        throw ProtocolError{"BAD_VALUE"};
    }
    for (char ch : raw) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            throw ProtocolError{"BAD_VALUE"};
        }
    }
    i64 value = stoll(raw);
    if (value < low || value > high) {
        throw ProtocolError{"BAD_VALUE"};
    }
    return value;
}

string parse_identifier(const string &raw) {
    if (raw.empty() || raw.size() > 16) {
        throw ProtocolError{"BAD_ID"};
    }
    for (char ch : raw) {
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) {
            throw ProtocolError{"BAD_ID"};
        }
    }
    return raw;
}

string parse_name(const string &raw) {
    if (raw.empty() || raw.size() > 16) {
        throw ProtocolError{"BAD_VALUE"};
    }
    for (char ch : raw) {
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) {
            throw ProtocolError{"BAD_VALUE"};
        }
    }
    return raw;
}

i64 parse_days(const string &raw) {
    if (raw.empty()) {
        throw ProtocolError{"BAD_DAYS"};
    }
    const char *names[DAYS_PER_CYCLE] = {"MON", "TUE", "WED", "THU", "FRI", "SAT", "SUN"};
    i64 mask = 0;
    size_t start = 0;
    while (start <= raw.size()) {
        size_t comma = raw.find(',', start);
        string part = comma == string::npos ? raw.substr(start) : raw.substr(start, comma - start);
        int found = -1;
        for (int index = 0; index < DAYS_PER_CYCLE; ++index) {
            if (part == names[index]) {
                found = index;
                break;
            }
        }
        if (found < 0) {
            throw ProtocolError{"BAD_DAYS"};
        }
        i64 bit = static_cast<i64>(1) << found;
        if ((mask & bit) != 0) {
            throw ProtocolError{"BAD_DAYS"};
        }
        mask |= bit;
        if (comma == string::npos) {
            break;
        }
        start = comma + 1;
    }
    return mask;
}

void require_keys(const map<string, string> &args, initializer_list<const char *> keys) {
    for (const char *key : keys) {
        if (args.count(key) == 0) {
            throw ProtocolError{"MISSING_ARG"};
        }
    }
}

void reject_unknown(const map<string, string> &args, initializer_list<const char *> allowed) {
    for (const auto &entry : args) {
        bool known = false;
        for (const char *key : allowed) {
            if (entry.first == key) {
                known = true;
                break;
            }
        }
        if (!known) {
            throw ProtocolError{"BAD_KEY"};
        }
    }
}

} // namespace engine
