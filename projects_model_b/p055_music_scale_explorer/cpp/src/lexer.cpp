#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

static bool digitsOnly(const string &value, size_t start) {
    if (start >= value.size()) {
        return false;
    }
    for (size_t index = start; index < value.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(value[index]))) {
            return false;
        }
    }
    return true;
}

i64 parseInt(const string &raw, i64 low, i64 high) {
    if (raw.empty()) {
        fail(Status::BadArg);
    }
    size_t start = (raw[0] == '+' || raw[0] == '-') ? 1 : 0;
    if (!digitsOnly(raw, start)) {
        fail(Status::BadArg);
    }
    i64 value = 0;
    try {
        value = stoll(raw);
    } catch (const exception &) {
        fail(Status::BadRange);
    }
    if (value < low || value > high) {
        fail(Status::BadRange);
    }
    return value;
}

string parseId(const string &raw) {
    if (raw.empty() || !isalpha(static_cast<unsigned char>(raw[0]))) {
        fail(Status::BadArg);
    }
    if (raw.size() > 24) {
        fail(Status::BadArg);
    }
    for (size_t index = 1; index < raw.size(); ++index) {
        char ch = raw[index];
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            fail(Status::BadArg);
        }
    }
    return raw;
}

string parseName(const string &raw) {
    if (raw.empty() || raw.size() > 24) {
        fail(Status::BadArg);
    }
    if (!isalnum(static_cast<unsigned char>(raw[0]))) {
        fail(Status::BadArg);
    }
    for (size_t index = 1; index < raw.size(); ++index) {
        char ch = raw[index];
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            fail(Status::BadArg);
        }
    }
    return raw;
}

vector<int> parsePattern(const string &raw) {
    vector<string> parts;
    string current;
    for (char ch : raw) {
        if (ch == ',') {
            parts.push_back(current);
            current.clear();
        } else {
            current.push_back(ch);
        }
    }
    parts.push_back(current);
    if (parts.size() < 3 || parts.size() > 12) {
        fail(Status::BadRange);
    }
    vector<int> steps;
    int total = 0;
    for (const string &part : parts) {
        if (part.empty() || !digitsOnly(part, 0)) {
            fail(Status::BadArg);
        }
        int value = 0;
        try {
            value = stoi(part);
        } catch (const exception &) {
            fail(Status::BadRange);
        }
        if (value < 1 || value > 12) {
            fail(Status::BadRange);
        }
        steps.push_back(value);
        total += value;
    }
    if (total > 48) {
        fail(Status::BadRange);
    }
    return steps;
}

string parseEnum(const string &raw, const vector<string> &allowed) {
    if (find(allowed.begin(), allowed.end(), raw) == allowed.end()) {
        fail(Status::BadArg);
    }
    return raw;
}

int parseFlag(const string &raw) {
    return static_cast<int>(parseInt(raw, 0, 1));
}

unordered_map<string, string> parseFields(const vector<string> &tokens,
                                          const vector<string> &allowed) {
    unordered_map<string, string> fields;
    for (const string &token : tokens) {
        size_t equal = token.find('=');
        if (equal == string::npos || token.find('=', equal + 1) != string::npos) {
            fail(Status::BadArg);
        }
        string key = token.substr(0, equal);
        string value = token.substr(equal + 1);
        if (key.empty() || value.empty()) {
            fail(Status::BadArg);
        }
        if (find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            fail(Status::BadArg);
        }
        if (fields.count(key) != 0) {
            fail(Status::BadArg);
        }
        fields.emplace(key, value);
    }
    return fields;
}

void requireFields(const unordered_map<string, string> &fields,
                   const vector<string> &names) {
    for (const string &name : names) {
        if (fields.count(name) == 0) {
            fail(Status::BadArg);
        }
    }
}

} // namespace engine
