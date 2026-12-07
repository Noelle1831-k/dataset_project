#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

string trim_text(const string &raw) {
    size_t begin = 0;
    size_t end = raw.size();
    while (begin < end && isspace(static_cast<unsigned char>(raw[begin]))) {
        begin += 1;
    }
    while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1]))) {
        end -= 1;
    }
    return raw.substr(begin, end - begin);
}

string upper_text(string text) {
    for (char &ch : text) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}

bool all_alpha(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (!isalpha(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

}  // namespace

bool split_line(const string &raw, string &verb, vector<string> &tokens) {
    string text = trim_text(raw);
    if (text.empty()) {
        throw Fault("EMPTY");
    }
    tokens.clear();
    string current;
    for (char ch : text) {
        if (isspace(static_cast<unsigned char>(ch))) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    if (tokens.size() > 12) {
        throw Fault("SYNTAX");
    }
    verb = upper_text(tokens[0]);
    if (!all_alpha(verb)) {
        throw Fault("SYNTAX");
    }
    tokens.erase(tokens.begin());
    return true;
}

Fields parse_pairs(const vector<string> &tokens) {
    Fields fields;
    for (const string &item : tokens) {
        size_t eq = item.find('=');
        if (eq == string::npos || eq == 0 || eq + 1 >= item.size() ||
            item.find('=', eq + 1) != string::npos) {
            throw Fault("SYNTAX");
        }
        string key = item.substr(0, eq);
        string value = item.substr(eq + 1);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
            if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
                throw Fault("SYNTAX");
            }
        }
        for (const auto &existing : fields) {
            if (existing.first == key) {
                throw Fault("SYNTAX");
            }
        }
        fields.emplace_back(key, value);
    }
    return fields;
}

i64 decode_int(const string &text, i64 low, i64 high) {
    size_t pos = 0;
    bool negative = false;
    if (pos < text.size() && (text[pos] == '+' || text[pos] == '-')) {
        negative = text[pos] == '-';
        pos += 1;
    }
    if (pos >= text.size()) {
        throw Fault("BAD_ARG");
    }
    for (size_t index = pos; index < text.size(); index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            throw Fault("BAD_ARG");
        }
    }
    if (text.size() - pos > 12) {
        throw Fault("RANGE");
    }
    i64 value = 0;
    for (; pos < text.size(); pos += 1) {
        value = value * 10 + (text[pos] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw Fault("RANGE");
    }
    return value;
}

const string &require_field(const Fields &fields, const char *key) {
    for (const auto &entry : fields) {
        if (entry.first == key) {
            return entry.second;
        }
    }
    throw Fault("BAD_ARG");
}

bool has_field(const Fields &fields, const char *key) {
    for (const auto &entry : fields) {
        if (entry.first == key) {
            return true;
        }
    }
    return false;
}

string require_choice(const Fields &fields, const char *key,
                      initializer_list<const char *> options) {
    string value = upper_text(require_field(fields, key));
    for (const char *option : options) {
        if (value == option) {
            return value;
        }
    }
    throw Fault("BAD_ARG");
}

void reject_extra(const Fields &fields, initializer_list<const char *> allowed) {
    for (const auto &entry : fields) {
        bool known = false;
        for (const char *key : allowed) {
            if (entry.first == key) {
                known = true;
                break;
            }
        }
        if (!known) {
            throw Fault("BAD_ARG");
        }
    }
}

}  // namespace engine
