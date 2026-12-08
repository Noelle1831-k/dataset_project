#include "common.hpp"
using namespace std;
using namespace engine;

void engine::fail(const string &code) { throw CliError(code); }

TokenLine engine::lex_line(const string &line) {
    istringstream stream(line);
    TokenLine result;
    string token;
    if (!(stream >> result.command)) fail("ERR_SYNTAX");
    for (char &ch : result.command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    while (stream >> token) result.tokens.push_back(token);
    return result;
}

Fields engine::parse_fields(const vector<string> &tokens) {
    Fields fields;
    for (const string &token : tokens) {
        const size_t equal = token.find('=');
        if (equal == string::npos || equal == 0 || equal + 1 == token.size() ||
            token.find('=', equal + 1) != string::npos) fail("ERR_SYNTAX");
        const string key = token.substr(0, equal);
        if (!(isalpha(static_cast<unsigned char>(key[0])))) fail("ERR_ARG");
        for (char ch : key) {
            if (!(islower(static_cast<unsigned char>(ch)) || isdigit(static_cast<unsigned char>(ch)) || ch == '_')) fail("ERR_ARG");
        }
        if (fields.values.count(key) != 0) fail("ERR_ARG");
        fields.values[key] = token.substr(equal + 1);
    }
    return fields;
}

bool engine::has_field(const Fields &fields, const string &key) {
    return fields.values.find(key) != fields.values.end();
}

string engine::require_field(const Fields &fields, const string &key) {
    const auto found = fields.values.find(key);
    if (found == fields.values.end()) fail("ERR_ARG");
    return found->second;
}

void engine::reject_unknown(const Fields &fields, initializer_list<const char *> allowed) {
    for (const auto &entry : fields.values) {
        bool known = false;
        for (const char *name : allowed) known = known || entry.first == name;
        if (!known) fail("ERR_ARG");
    }
}

i64 engine::decode_int(const string &text, i64 low, i64 high) {
    if (text.empty() || text == "-") fail("ERR_ARG");
    size_t index = text[0] == '-' ? 1 : 0;
    if (index == text.size()) fail("ERR_ARG");
    i64 value = 0;
    for (; index < text.size(); index += 1) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) fail("ERR_ARG");
        if (value > 1000000000000LL) fail("ERR_RANGE");
        value = value * 10 + (text[index] - '0');
    }
    if (text[0] == '-') value = -value;
    if (value < low || value > high) fail("ERR_RANGE");
    return value;
}

string engine::decode_id(const string &text) {
    if (text.empty() || text.size() > 16 || !islower(static_cast<unsigned char>(text[0]))) fail("ERR_ID");
    for (char ch : text) {
        if (!(islower(static_cast<unsigned char>(ch)) || isdigit(static_cast<unsigned char>(ch)) || ch == '_')) fail("ERR_ID");
    }
    return text;
}

string engine::decode_choice(const string &text, initializer_list<const char *> choices) {
    for (const char *choice : choices) if (text == choice) return text;
    fail("ERR_ARG");
}
