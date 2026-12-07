#include "common.hpp"
using namespace std;
using namespace engine;
Tokens engine::lexTokenize(const std::string &line) {
    istringstream stream(line);
    Tokens tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}
int engine::lexInt(const std::string &text, int low, int high) {
    if (text.empty()) throw Error("ERR_TYPE");
    size_t at = text[0] == '-' ? 1 : 0;
    if (at == text.size()) throw Error("ERR_TYPE");
    i64 value = 0;
    for (; at < text.size(); ++at) {
        if (!isdigit(static_cast<unsigned char>(text[at]))) throw Error("ERR_TYPE");
        if (value < 1000000000000LL) value = value * 10 + (text[at] - '0');
    }
    if (text[0] == '-') value = -value;
    if (value < low || value > high) throw Error("ERR_RANGE");
    return static_cast<int>(value);
}
string engine::lexId(const string &text) {
    if (text.size() < 1 || text.size() > 12) throw Error("ERR_ARG");
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch))) throw Error("ERR_ARG");
    }
    return text;
}
string engine::lexMode(const string &text) {
    if (text.empty()) throw Error("ERR_ARG");
    string mode;
    for (char ch : text) {
        if (!isalpha(static_cast<unsigned char>(ch))) throw Error("ERR_ARG");
        mode.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    return mode;
}
Fields engine::lexFields(const Tokens &tokens, const vector<string> &allowed,
                         const vector<string> &required) {
    Fields fields;
    for (const string &token : tokens) {
        size_t at = token.find('=');
        if (at == string::npos || at == 0) throw Error("ERR_SYNTAX");
        string key = token.substr(0, at);
        string value = token.substr(at + 1);
        if (find(allowed.begin(), allowed.end(), key) == allowed.end()
            || fields.count(key) != 0 || value.empty()) throw Error("ERR_ARG");
        fields[key] = value;
    }
    for (const string &key : required) {
        if (fields.count(key) == 0) throw Error("ERR_ARG");
    }
    return fields;
}
