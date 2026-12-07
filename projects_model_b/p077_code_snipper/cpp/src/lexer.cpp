#include "common.hpp"

using namespace std;
using namespace engine;

string engine::trim_line(const string &raw) {
    const string whitespace = " \t\r\n";
    const size_t first = raw.find_first_not_of(whitespace);
    if (first == string::npos) return "";
    const size_t last = raw.find_last_not_of(whitespace);
    return raw.substr(first, last - first + 1);
}

vector<string> engine::tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

i64 engine::decode_int(const string &text, i64 minimum, i64 maximum) {
    if (text.empty() || !all_of(text.begin(), text.end(), [](unsigned char ch) { return isdigit(ch); })) {
        fail(Status::BadArg);
    }
    try {
        size_t consumed = 0;
        const long long value = stoll(text, &consumed);
        if (consumed != text.size() || value < minimum || value > maximum) fail(Status::BadArg);
        return static_cast<i64>(value);
    } catch (const exception &) {
        fail(Status::BadArg);
    }
}

ParsedLine engine::parse_line(const string &line) {
    const vector<string> tokens = tokenize(line);
    if (tokens.empty()) fail(Status::Empty);
    ParsedLine parsed;
    parsed.command = tokens[0];
    if (parsed.command.find('=') != string::npos || parsed.command.size() > 32) fail(Status::Syntax);
    for (size_t index = 1; index < tokens.size(); ++index) {
        const size_t split = tokens[index].find('=');
        if (split == string::npos) fail(Status::Syntax);
        const string key = tokens[index].substr(0, split);
        const string value = tokens[index].substr(split + 1);
        if (key.empty() || key.size() > 32 || value.size() > 160) fail(Status::Syntax);
        if (parsed.fields.has(key)) fail(Status::Syntax);
        parsed.fields.values[key] = value;
    }
    return parsed;
}

void engine::reject_unknown(const Fields &fields, const vector<string> &allowed) {
    for (const auto &entry : fields.values) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) fail(Status::BadArg);
    }
}

void engine::require_fields(const Fields &fields, const vector<string> &required) {
    for (const string &key : required) {
        if (!fields.has(key)) fail(Status::BadArg);
    }
}

i64 engine::get_int(const Fields &fields, const string &key, i64 minimum, i64 maximum) {
    if (!fields.has(key)) fail(Status::BadArg);
    return decode_int(fields.at(key), minimum, maximum);
}
