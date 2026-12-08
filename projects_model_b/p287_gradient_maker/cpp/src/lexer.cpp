#include "common.hpp"

#include <cctype>

using namespace std;

namespace engine {

const char *statusCode(Status status) {
    switch (status) {
        case Status::BadCmd: return "BAD_CMD";
        case Status::BadArg: return "BAD_ARG";
        case Status::BadId: return "BAD_ID";
        case Status::BadKey: return "BAD_KEY";
        case Status::BadRange: return "BAD_RANGE";
        case Status::BadType: return "BAD_TYPE";
        case Status::BadColor: return "BAD_COLOR";
        case Status::Duplicate: return "DUP_ID";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Limit: return "LIMIT";
        case Status::Empty: return "EMPTY";
        case Status::Ok: break;
    }
    return "OK";
}

void splitLine(const string &line, string &keyword, vector<string> &tokens) {
    keyword.clear();
    tokens.clear();
    vector<string> parts;
    string current;
    for (size_t index = 0; index < line.size(); ++index) {
        char ch = line[index];
        if (isspace(static_cast<unsigned char>(ch))) {
            if (!current.empty()) {
                parts.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        parts.push_back(current);
    }
    if (parts.empty()) {
        return;
    }
    keyword = parts[0];
    for (size_t index = 0; index < keyword.size(); ++index) {
        keyword[index] = static_cast<char>(toupper(static_cast<unsigned char>(keyword[index])));
    }
    tokens.assign(parts.begin() + 1, parts.end());
}

Status parseFields(const vector<string> &tokens, const vector<string> &allowed, Fields &fields) {
    fields.clear();
    for (const string &token : tokens) {
        size_t split = token.find('=');
        if (split == string::npos) {
            return Status::BadArg;
        }
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        for (size_t index = 0; index < key.size(); ++index) {
            key[index] = static_cast<char>(tolower(static_cast<unsigned char>(key[index])));
        }
        if (key.empty() || find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            return Status::BadKey;
        }
        if (fields.count(key) > 0) {
            return Status::BadArg;
        }
        fields[key] = value;
    }
    return Status::Ok;
}

bool hasKey(const Fields &fields, const string &key) {
    return fields.find(key) != fields.end();
}

Status requireKeys(const Fields &fields, const vector<string> &names) {
    for (const string &name : names) {
        if (fields.find(name) == fields.end()) {
            return Status::BadArg;
        }
    }
    return Status::Ok;
}

Status parseIntField(const Fields &fields, const string &key, i64 low, i64 high, i64 &value) {
    Fields::const_iterator it = fields.find(key);
    if (it == fields.end()) {
        return Status::BadArg;
    }
    const string &raw = it->second;
    if (raw.empty()) {
        return Status::BadArg;
    }
    i64 parsed = 0;
    for (size_t index = 0; index < raw.size(); ++index) {
        char ch = raw[index];
        if (ch < '0' || ch > '9') {
            return Status::BadArg;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > high) {
            return Status::BadRange;
        }
    }
    if (parsed < low) {
        return Status::BadRange;
    }
    value = parsed;
    return Status::Ok;
}

Status parseId(const Fields &fields, string &value, const string &key) {
    Fields::const_iterator it = fields.find(key);
    if (it == fields.end()) {
        return Status::BadArg;
    }
    const string &raw = it->second;
    bool valid = !raw.empty() && raw.size() <= 12;
    if (valid) {
        char first = raw[0];
        valid = (first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z');
        for (size_t index = 1; valid && index < raw.size(); ++index) {
            char ch = raw[index];
            bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
            bool digit = ch >= '0' && ch <= '9';
            valid = letter || digit || ch == '_';
        }
    }
    if (!valid) {
        return Status::BadId;
    }
    value = raw;
    return Status::Ok;
}

Status parseColor(const Fields &fields, i64 rgb[3], const string &key) {
    Fields::const_iterator it = fields.find(key);
    if (it == fields.end()) {
        return Status::BadArg;
    }
    const string &raw = it->second;
    if (raw.size() != 6) {
        return Status::BadColor;
    }
    for (size_t index = 0; index < 6; ++index) {
        char ch = raw[index];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'F';
        bool lower = ch >= 'a' && ch <= 'f';
        if (!digit && !upper && !lower) {
            return Status::BadColor;
        }
    }
    for (size_t channel = 0; channel < 3; ++channel) {
        i64 value = 0;
        for (size_t offset = 0; offset < 2; ++offset) {
            char ch = raw[channel * 2 + offset];
            i64 digit = ch - '0';
            if (ch >= 'A' && ch <= 'F') {
                digit = ch - 'A' + 10;
            } else if (ch >= 'a' && ch <= 'f') {
                digit = ch - 'a' + 10;
            }
            value = value * 16 + digit;
        }
        rgb[channel] = value;
    }
    return Status::Ok;
}

Status parseType(const Fields &fields, string &value, const string &key) {
    Fields::const_iterator it = fields.find(key);
    if (it == fields.end()) {
        return Status::BadArg;
    }
    string raw = it->second;
    for (size_t index = 0; index < raw.size(); ++index) {
        raw[index] = static_cast<char>(tolower(static_cast<unsigned char>(raw[index])));
    }
    if (raw != "linear" && raw != "radial") {
        return Status::BadType;
    }
    value = raw;
    return Status::Ok;
}

}  // namespace engine
