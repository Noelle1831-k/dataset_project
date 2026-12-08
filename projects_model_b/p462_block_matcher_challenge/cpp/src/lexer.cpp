#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Fields engine::decode_fields(const vector<string> &tokens) {
    Fields fields;
    for (const string &token : tokens) {
        const size_t split = token.find('=');
        if (split == string::npos) {
            throw CliError("ERR ARGS");
        }
        const string key = token.substr(0, split);
        const string value = token.substr(split + 1);
        if (key.empty() || value.empty() || fields.count(key) > 0) {
            throw CliError("ERR ARGS");
        }
        fields[key] = value;
    }
    return fields;
}

i64 engine::decode_int(const string &text, i64 low, i64 high) {
    size_t start = 0;
    if (!text.empty() && text[0] == '-') {
        start = 1;
    }
    if (text.empty() || start == text.size()) {
        throw CliError("ERR ARGS");
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') {
            throw CliError("ERR ARGS");
        }
    }
    i64 value = 0;
    try {
        value = stoll(text);
    } catch (const exception &) {
        throw CliError("ERR RANGE");
    }
    if (value < low || value > high) {
        throw CliError("ERR RANGE");
    }
    return value;
}

vector<string> engine::require_fields(
    const Fields &fields, const vector<string> &names) {
    if (fields.size() != names.size()) {
        throw CliError("ERR ARGS");
    }
    vector<string> values;
    for (const string &name : names) {
        const auto found = fields.find(name);
        if (found == fields.end()) {
            throw CliError("ERR ARGS");
        }
        values.push_back(found->second);
    }
    return values;
}

void engine::require_no_fields(const vector<string> &tokens) {
    if (tokens.size() > 1) {
        throw CliError("ERR ARGS");
    }
}
