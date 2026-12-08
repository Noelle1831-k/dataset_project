#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const size_t kMaxLine = 2048;
const size_t kMaxId = 12;
const size_t kMaxKey = 16;

string trimCopy(const string &raw) {
    size_t begin = 0;
    size_t end = raw.size();
    while (begin < end && isspace(static_cast<unsigned char>(raw[begin])) != 0) {
        begin += 1;
    }
    while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1])) != 0) {
        end -= 1;
    }
    return raw.substr(begin, end - begin);
}

bool validVerb(const string &word) {
    if (word.empty()) {
        return false;
    }
    for (char ch : word) {
        if (ch < 'A' || ch > 'Z') {
            return false;
        }
    }
    return true;
}

bool validKey(const string &word) {
    if (word.empty() || word.size() > kMaxKey) {
        return false;
    }
    for (char ch : word) {
        if (ch < 'a' || ch > 'z') {
            return false;
        }
    }
    return true;
}

vector<string> splitWords(const string &text) {
    vector<string> parts;
    size_t index = 0;
    while (index < text.size()) {
        while (index < text.size() && isspace(static_cast<unsigned char>(text[index])) != 0) {
            index += 1;
        }
        size_t start = index;
        while (index < text.size() && isspace(static_cast<unsigned char>(text[index])) == 0) {
            index += 1;
        }
        if (index > start) {
            parts.push_back(text.substr(start, index - start));
        }
    }
    return parts;
}

}  // namespace

bool engine::hasKey(const ValueSet &values, const string &key) {
    return hasNum(values, key) || hasText(values, key);
}

bool engine::hasNum(const ValueSet &values, const string &key) {
    return values.nums.find(key) != values.nums.end();
}

bool engine::hasText(const ValueSet &values, const string &key) {
    return values.texts.find(key) != values.texts.end();
}

i64 engine::numValue(const ValueSet &values, const string &key) {
    return values.nums.at(key);
}

string engine::textValue(const ValueSet &values, const string &key) {
    return values.texts.at(key);
}

bool engine::isBlankLine(const string &line) {
    return trimCopy(line).empty();
}

bool engine::tokenizeLine(const string &line, Request &out, string &err) {
    string text = trimCopy(line);
    if (text.size() > kMaxLine) {
        err = "BAD_SYNTAX";
        return false;
    }
    vector<string> parts = splitWords(text);
    if (parts.empty() || !validVerb(parts[0])) {
        err = "BAD_SYNTAX";
        return false;
    }
    out.verb = parts[0];
    out.fields.clear();
    for (size_t index = 1; index < parts.size(); index += 1) {
        const string &token = parts[index];
        size_t eq = token.find('=');
        if (eq == string::npos || token.find('=', eq + 1) != string::npos) {
            err = "BAD_SYNTAX";
            return false;
        }
        string key = token.substr(0, eq);
        string value = token.substr(eq + 1);
        if (!validKey(key) || value.empty()) {
            err = "BAD_SYNTAX";
            return false;
        }
        for (const Field &seen : out.fields) {
            if (seen.key == key) {
                err = "BAD_SYNTAX";
                return false;
            }
        }
        out.fields.push_back(Field{key, value});
    }
    return true;
}

bool engine::decodeInt(const string &raw, i64 low, i64 high, i64 &out) {
    if (raw.empty()) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (raw[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= raw.size()) {
        return false;
    }
    i64 value = 0;
    for (size_t index = start; index < raw.size(); index += 1) {
        char ch = raw[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<i64>(ch - '0');
        if (value > 1000000000000LL) {
            return false;
        }
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool engine::decodeId(const string &raw, string &out) {
    if (raw.empty() || raw.size() > kMaxId) {
        return false;
    }
    if (raw[0] < 'a' || raw[0] > 'z') {
        return false;
    }
    for (char ch : raw) {
        bool allowed = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!allowed) {
            return false;
        }
    }
    out = raw;
    return true;
}

bool engine::decodeMode(const string &raw, string &out) {
    const vector<string> &modes = domModes();
    if (find(modes.begin(), modes.end(), raw) == modes.end()) {
        return false;
    }
    out = raw;
    return true;
}

bool engine::decodeChoice(const string &raw, const vector<string> &options, string &out) {
    if (find(options.begin(), options.end(), raw) == options.end()) {
        return false;
    }
    out = raw;
    return true;
}

bool engine::decodeRequest(const vector<Field> &fields, const Schema &schema,
                           const vector<string> &required, ValueSet &out, string &err) {
    out.nums.clear();
    out.texts.clear();
    for (const string &key : required) {
        bool present = false;
        for (const Field &field : fields) {
            if (field.key == key) {
                present = true;
                break;
            }
        }
        if (!present) {
            err = "BAD_ARG";
            return false;
        }
    }
    for (const Field &field : fields) {
        Schema::const_iterator found = schema.find(field.key);
        if (found == schema.end()) {
            err = "BAD_KEY";
            return false;
        }
        const FieldSpec &spec = found->second;
        if (spec.kind == FieldKind::Int) {
            i64 value = 0;
            if (!decodeInt(field.value, spec.low, spec.high, value)) {
                err = "BAD_VALUE";
                return false;
            }
            out.nums[field.key] = value;
        } else if (spec.kind == FieldKind::Id) {
            string value;
            if (!decodeId(field.value, value)) {
                err = "BAD_VALUE";
                return false;
            }
            out.texts[field.key] = value;
        } else if (spec.kind == FieldKind::Mode) {
            string value;
            if (!decodeMode(field.value, value)) {
                err = "UNKNOWN_MODE";
                return false;
            }
            out.texts[field.key] = value;
        } else {
            string value;
            if (!decodeChoice(field.value, spec.options, value)) {
                err = spec.code;
                return false;
            }
            out.texts[field.key] = value;
        }
    }
    return true;
}
