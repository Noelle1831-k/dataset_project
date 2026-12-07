#include "common.hpp"

#include <cctype>
#include <climits>
#include <string>

using namespace std;

namespace engine {

namespace {

bool allAlpha(const string &text) {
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

string lowerOf(const string &text) {
    string out;
    out.reserve(text.size());
    for (char ch : text) {
        out.push_back(static_cast<char>(tolower(static_cast<unsigned char>(ch))));
    }
    return out;
}

}  // namespace

vector<string> tokenize(const string &line) {
    if (line.size() > 4096) {
        throw Fault("SYNTAX");
    }
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && isspace(static_cast<unsigned char>(line[begin])) != 0) {
        begin += 1;
    }
    while (end > begin && isspace(static_cast<unsigned char>(line[end - 1])) != 0) {
        end -= 1;
    }
    if (begin == end || line[begin] == '#') {
        return {};
    }
    vector<string> tokens;
    string current;
    for (size_t i = begin; i < end; i += 1) {
        char ch = line[i];
        if (isspace(static_cast<unsigned char>(ch)) != 0) {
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
    if (tokens.size() > 16) {
        throw Fault("SYNTAX");
    }
    return tokens;
}

string commandOf(const vector<string> &tokens) {
    if (tokens.empty()) {
        throw Fault("SYNTAX");
    }
    string head = tokens.front();
    for (char &ch : head) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (!allAlpha(head) || head.size() > 12) {
        throw Fault("SYNTAX");
    }
    return head;
}

Fields fieldMap(const vector<string> &tokens) {
    Fields fields;
    for (size_t i = 1; i < tokens.size(); i += 1) {
        const string &token = tokens[i];
        size_t cut = token.find('=');
        if (cut == string::npos || cut < 1 || cut + 1 >= token.size()) {
            throw Fault("SYNTAX");
        }
        string key = lowerOf(token.substr(0, cut));
        if (!allAlpha(key)) {
            throw Fault("SYNTAX");
        }
        if (fields.find(key) != fields.end()) {
            throw Fault("SYNTAX");
        }
        fields[key] = token.substr(cut + 1);
    }
    return fields;
}

void rejectUnknown(const Fields &fields, const vector<string> &allowed) {
    for (const auto &entry : fields) {
        bool known = false;
        for (const string &key : allowed) {
            if (entry.first == key) {
                known = true;
                break;
            }
        }
        if (!known) {
            throw Fault("SYNTAX");
        }
    }
}

void requireKeys(const Fields &fields, const vector<string> &keys) {
    for (const string &key : keys) {
        if (fields.find(key) == fields.end()) {
            throw Fault("ARG");
        }
    }
}

i64 decodeInt(const Fields &fields, const string &key, i64 low, i64 high) {
    auto it = fields.find(key);
    if (it == fields.end()) {
        throw Fault("ARG");
    }
    const string &raw = it->second;
    bool negative = false;
    size_t start = 0;
    if (!raw.empty() && (raw[0] == '+' || raw[0] == '-')) {
        negative = raw[0] == '-';
        start = 1;
    }
    if (start >= raw.size()) {
        throw Fault("ARG");
    }
    for (size_t i = start; i < raw.size(); i += 1) {
        if (isdigit(static_cast<unsigned char>(raw[i])) == 0) {
            throw Fault("ARG");
        }
    }
    i64 value = 0;
    bool overflow = false;
    for (size_t i = start; i < raw.size(); i += 1) {
        i64 digit = raw[i] - '0';
        if (value > (LLONG_MAX - digit) / 10) {
            overflow = true;
            break;
        }
        value = value * 10 + digit;
    }
    if (overflow) {
        throw Fault("RANGE");
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw Fault("RANGE");
    }
    return value;
}

i64 decodeIntOr(const Fields &fields, const string &key, i64 low, i64 high,
                i64 fallback) {
    auto it = fields.find(key);
    if (it == fields.end()) {
        return fallback;
    }
    return decodeInt(fields, key, low, high);
}

string decodeWord(const Fields &fields, const string &key, size_t low, size_t high) {
    auto it = fields.find(key);
    if (it == fields.end()) {
        throw Fault("ARG");
    }
    string raw = lowerOf(it->second);
    if (!allAlpha(raw) || raw.size() < low || raw.size() > high) {
        throw Fault("ARG");
    }
    return raw;
}

string decodeWordOr(const Fields &fields, const string &key, size_t low, size_t high,
                    const string &fallback) {
    auto it = fields.find(key);
    if (it == fields.end()) {
        return fallback;
    }
    return decodeWord(fields, key, low, high);
}

string decodeId(const Fields &fields, const string &key, size_t low, size_t high) {
    auto it = fields.find(key);
    if (it == fields.end()) {
        throw Fault("ARG");
    }
    string raw = lowerOf(it->second);
    if (raw.size() < low || raw.size() > high) {
        throw Fault("ARG");
    }
    if (isalpha(static_cast<unsigned char>(raw[0])) == 0) {
        throw Fault("ARG");
    }
    for (size_t i = 1; i < raw.size(); i += 1) {
        char ch = raw[i];
        if (isalnum(static_cast<unsigned char>(ch)) == 0) {
            throw Fault("ARG");
        }
    }
    return raw;
}

string decodeChoice(const Fields &fields, const string &key,
                    const vector<string> &allowed, const string &fallback) {
    auto it = fields.find(key);
    if (it == fields.end()) {
        return fallback;
    }
    string raw = lowerOf(it->second);
    for (const string &candidate : allowed) {
        if (raw == candidate) {
            return raw;
        }
    }
    throw Fault("ARG");
}

}  // namespace engine
