#include "common.hpp"
#include <cctype>

namespace engine {
using namespace std;

void fail(const string &code) {
    throw CliError{code};
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Fields parseFields(const vector<string> &tokens) {
    Fields fields;
    for (const string &token : tokens) {
        const size_t eq = token.find('=');
        if (eq == string::npos || eq == 0) {
            fail("SYNTAX");
        }
        const string key = token.substr(0, eq);
        if (fields.count(key) != 0) {
            fail("SYNTAX");
        }
        fields[key] = token.substr(eq + 1);
    }
    return fields;
}

void checkKeys(const Fields &fields, const vector<string> &allowed) {
    for (const auto &entry : fields) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            fail("SYNTAX");
        }
    }
}

bool hasKey(const Fields &fields, const string &key) {
    return fields.find(key) != fields.end();
}

i64 requireInt(const Fields &fields, const string &key, i64 low, i64 high) {
    const auto found = fields.find(key);
    if (found == fields.end()) {
        fail("MISSING_ARG");
    }
    const string &text = found->second;
    size_t start = (!text.empty() && text[0] == '-') ? 1 : 0;
    if (start >= text.size()) {
        fail("BAD_ARG");
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            fail("BAD_ARG");
        }
    }
    i64 value = 0;
    try {
        value = stoll(text);
    } catch (const exception &) {
        fail("RANGE");
    }
    if (value < low || value > high) {
        fail("RANGE");
    }
    return value;
}

i64 optionalInt(const Fields &fields, const string &key, i64 low, i64 high,
                i64 fallback) {
    if (!hasKey(fields, key)) {
        return fallback;
    }
    return requireInt(fields, key, low, high);
}

string requireStr(const Fields &fields, const string &key, size_t maxLength) {
    const auto found = fields.find(key);
    if (found == fields.end()) {
        fail("MISSING_ARG");
    }
    const string &value = found->second;
    if (value.empty() || value.size() > maxLength) {
        fail("BAD_ARG");
    }
    for (char raw : value) {
        const unsigned char ch = static_cast<unsigned char>(raw);
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            fail("BAD_ARG");
        }
    }
    return value;
}

string optionalEnum(const Fields &fields, const string &key,
                    const vector<string> &choices, const string &fallback) {
    if (!hasKey(fields, key)) {
        return fallback;
    }
    string value = fields.at(key);
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    if (find(choices.begin(), choices.end(), value) == choices.end()) {
        fail("BAD_ARG");
    }
    return value;
}

}  // namespace engine
