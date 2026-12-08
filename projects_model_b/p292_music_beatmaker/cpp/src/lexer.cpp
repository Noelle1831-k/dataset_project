#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string& raw) {
    istringstream stream(raw);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

Fields engine::decode_fields(const vector<string>& tokens) {
    Fields fields;
    for (const string& token : tokens) {
        size_t equals = token.find('=');
        if (equals == string::npos || token.rfind('=') != equals) {
            throw InputError("SYNTAX", "expected key=value");
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        if (key.empty() || value.empty()) throw InputError("SYNTAX", "empty key or value");
        if (fields.find(key) != fields.end()) throw InputError("DUP_KEY", "duplicate field");
        fields[key] = value;
    }
    return fields;
}

optional<i64> engine::as_int(const Fields& fields, const string& key, i64 low, i64 high,
                             bool required) {
    auto found = fields.find(key);
    if (found == fields.end()) {
        if (required) throw InputError("MISSING", "missing " + key);
        return nullopt;
    }
    const string& text = found->second;
    if (text.empty() || !all_of(text.begin(), text.end(), [](unsigned char ch) {
            return std::isdigit(ch) != 0;
        })) {
        throw InputError("BAD_INT", "invalid integer " + key);
    }
    i64 value = 0;
    try {
        value = stoll(text);
    } catch (const out_of_range&) {
        throw InputError("RANGE", "out of range " + key);
    }
    if (value < low || value > high) throw InputError("RANGE", "out of range " + key);
    return value;
}

optional<string> engine::as_word(const Fields& fields, const string& key, bool required) {
    auto found = fields.find(key);
    if (found == fields.end()) {
        if (required) throw InputError("MISSING", "missing " + key);
        return nullopt;
    }
    const string& text = found->second;
    if (text.size() > 48 || !all_of(text.begin(), text.end(), [](unsigned char ch) {
            return std::isalnum(ch) != 0;
        })) {
        throw InputError("BAD_ID", "invalid identifier");
    }
    return text;
}

string engine::as_choice(const Fields& fields, const string& key,
                         const vector<string>& choices) {
    auto found = fields.find(key);
    if (found == fields.end()) throw InputError("MISSING", "missing " + key);
    if (find(choices.begin(), choices.end(), found->second) == choices.end()) {
        throw InputError("BAD_CHOICE", "invalid " + key);
    }
    return found->second;
}

string engine::as_choice_default(const Fields& fields, const string& key,
                                 const vector<string>& choices, const string& fallback) {
    auto found = fields.find(key);
    if (found == fields.end()) return fallback;
    if (find(choices.begin(), choices.end(), found->second) == choices.end()) {
        throw InputError("BAD_CHOICE", "invalid " + key);
    }
    return found->second;
}

optional<Request> engine::parse_line(const string& raw) {
    vector<string> tokens = tokenize(raw);
    if (tokens.empty()) return nullopt;
    string verb = tokens.front();
    transform(verb.begin(), verb.end(), verb.begin(), [](unsigned char ch) {
        return static_cast<char>(std::toupper(ch));
    });
    static const vector<string> allowed = {
        "DEFINE", "PLACE", "REMOVE", "CONFIG", "FILTER", "ROLLBACK", "REPORT",
        "EXIT", "QUIT",
    };
    if (find(allowed.begin(), allowed.end(), verb) == allowed.end()) {
        throw InputError("BAD_VERB", "unknown command");
    }
    tokens.erase(tokens.begin());
    return Request{verb, decode_fields(tokens)};
}
