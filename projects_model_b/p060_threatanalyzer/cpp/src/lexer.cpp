#include "common.hpp"
using namespace std;
using namespace engine;

void engine::fail(const string &code) { throw ProtocolError(code); }

vector<string> engine::tokenize(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

map<string, string> engine::split_fields(const vector<string> &tokens) {
    map<string, string> fields;
    for (const string &token : tokens) {
        if (count(token.begin(), token.end(), '=') != 1) fail("syntax");
        const size_t mark = token.find('=');
        const string key = token.substr(0, mark);
        const string value = token.substr(mark + 1);
        if (key.empty() || value.empty() || fields.count(key)) fail("syntax");
        fields[key] = value;
    }
    return fields;
}

i64 engine::parse_int(const string &text, i64 low, i64 high) {
    if (text.empty()) fail("value");
    size_t used = 0;
    i64 value = 0;
    try {
        value = stoll(text, &used);
    } catch (const exception &) {
        fail("value");
    }
    if (used != text.size() || value < low || value > high) fail("value");
    return value;
}

string engine::parse_id(const string &text) {
    if (text.size() < 2 || text.size() > 7 || text[0] != 'T') fail("value");
    for (size_t index = 1; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') fail("value");
    }
    return text;
}

Comparison engine::comparison(const string &token) {
    const size_t mark = token.find_first_of("<>= ");
    if (mark == string::npos || mark == 0 || mark + 1 >= token.size()) fail("syntax");
    string op(1, token[mark]);
    if (token[mark] != '=' && mark + 1 < token.size() && token[mark + 1] == '=') {
        op.push_back('=');
    }
    if (op != "=" && op != ">=" && op != "<=" && op != ">" && op != "<") fail("syntax");
    const string value = token.substr(mark + op.size());
    if (value.empty()) fail("syntax");
    return Comparison{token.substr(0, mark), op, value};
}
