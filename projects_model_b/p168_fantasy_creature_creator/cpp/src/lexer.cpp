#include "common.hpp"

using namespace std;
using namespace engine;

bool Fields::has(const string &key) const {
    return values.find(key) != values.end();
}

string Fields::get(const string &key) const {
    auto it = values.find(key);
    return it == values.end() ? string() : it->second;
}

static string trim_copy(const string &raw) {
    size_t begin = 0;
    size_t end = raw.size();
    while (begin < end && isspace(static_cast<unsigned char>(raw[begin])) != 0) {
        ++begin;
    }
    while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1])) != 0) {
        --end;
    }
    return raw.substr(begin, end - begin);
}

ParsedLine engine::parse_line(const string &raw) {
    ParsedLine parsed;
    string trimmed = trim_copy(raw);
    if (trimmed.empty()) {
        throw ProtocolError("SYNTAX");
    }
    vector<string> tokens;
    size_t index = 0;
    while (index < trimmed.size()) {
        while (index < trimmed.size() && isspace(static_cast<unsigned char>(trimmed[index])) != 0) {
            ++index;
        }
        size_t start = index;
        while (index < trimmed.size() && isspace(static_cast<unsigned char>(trimmed[index])) == 0) {
            ++index;
        }
        if (index > start) {
            tokens.push_back(trimmed.substr(start, index - start));
        }
    }
    parsed.verb = tokens[0];
    for (char &ch : parsed.verb) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t i = 1; i < tokens.size(); ++i) {
        size_t split = tokens[i].find('=');
        if (split == string::npos || split == 0 || split + 1 == tokens[i].size()) {
            throw ProtocolError("SYNTAX");
        }
        string key = tokens[i].substr(0, split);
        string value = tokens[i].substr(split + 1);
        if (parsed.fields.has(key)) {
            throw ProtocolError("SYNTAX");
        }
        parsed.fields.values[key] = value;
    }
    return parsed;
}

i64 engine::to_int(const string &value) {
    size_t pos = 0;
    bool negative = false;
    if (!value.empty() && (value[0] == '+' || value[0] == '-')) {
        negative = value[0] == '-';
        pos = 1;
    }
    if (pos >= value.size() || value.size() - pos > 18) {
        throw ProtocolError("ARG");
    }
    i64 magnitude = 0;
    for (; pos < value.size(); ++pos) {
        if (isdigit(static_cast<unsigned char>(value[pos])) == 0) {
            throw ProtocolError("ARG");
        }
        magnitude = magnitude * 10 + static_cast<i64>(value[pos] - '0');
    }
    return negative ? -magnitude : magnitude;
}

i64 engine::demand_int(const Fields &fields, const string &key, i64 low, i64 high) {
    if (!fields.has(key)) {
        throw ProtocolError("ARG");
    }
    i64 number = to_int(fields.get(key));
    if (number < low || number > high) {
        throw ProtocolError("RANGE");
    }
    return number;
}

bool engine::opt_int(const Fields &fields, const string &key, i64 low, i64 high, i64 *out) {
    if (!fields.has(key)) {
        return false;
    }
    i64 number = to_int(fields.get(key));
    if (number < low || number > high) {
        throw ProtocolError("RANGE");
    }
    *out = number;
    return true;
}

string engine::demand_text(const Fields &fields, const string &key) {
    if (!fields.has(key)) {
        throw ProtocolError("ARG");
    }
    string value = fields.get(key);
    if (value.size() > 16) {
        throw ProtocolError("ARG");
    }
    return value;
}

bool engine::opt_text(const Fields &fields, const string &key, string *out) {
    if (!fields.has(key)) {
        return false;
    }
    string value = fields.get(key);
    if (value.size() > 16) {
        throw ProtocolError("ARG");
    }
    *out = value;
    return true;
}

bool engine::token_ok(const string &value) {
    if (value.empty()) {
        return false;
    }
    for (char ch : value) {
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

void engine::require_keys(const Fields &fields, const vector<string> &allowed) {
    for (const auto &entry : fields.values) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw ProtocolError("SYNTAX");
        }
    }
}
