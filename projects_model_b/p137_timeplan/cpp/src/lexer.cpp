#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::split_line(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::valid_name(const string &value, int limit) {
    if (value.empty() || static_cast<int>(value.size()) > limit) {
        return false;
    }
    for (char raw : value) {
        bool name = (raw >= 'a' && raw <= 'z') || (raw >= 'A' && raw <= 'Z') ||
                    (raw >= '0' && raw <= '9') || raw == '_' || raw == '-';
        if (!name) {
            return false;
        }
    }
    return true;
}

bool engine::parse_fields(const vector<string> &tokens, FieldMap &fields) {
    fields.values.clear();
    for (const string &token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 >= token.size()) {
            return false;
        }
        string key = token.substr(0, at);
        string value = token.substr(at + 1);
        if (fields.values.count(key) > 0) {
            return false;
        }
        fields.values[key] = value;
    }
    return true;
}

bool engine::decode_int(const string &raw, i64 low, i64 high, i64 &out) {
    if (raw.empty() || raw.size() > 12) {
        return false;
    }
    size_t first = (raw[0] == '-') ? 1 : 0;
    if (first == raw.size()) {
        return false;
    }
    for (size_t index = first; index < raw.size(); ++index) {
        if (raw[index] < '0' || raw[index] > '9') {
            return false;
        }
    }
    try {
        i64 value = stoll(raw);
        if (value < low || value > high) {
            return false;
        }
        out = value;
        return true;
    } catch (const exception &) {
        return false;
    }
}

bool engine::require_keys(const FieldMap &fields, const vector<string> &names) {
    for (const string &name : names) {
        if (!fields.has(name)) {
            return false;
        }
    }
    return true;
}

bool engine::unknown_keys(const FieldMap &fields, const vector<string> &allowed) {
    for (const auto &entry : fields.values) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            return true;
        }
    }
    return false;
}
