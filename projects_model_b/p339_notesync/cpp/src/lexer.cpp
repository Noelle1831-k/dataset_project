#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::tokenize(const string &raw, Line &line) {
    string text = raw;
    while (!text.empty() && isspace(static_cast<unsigned char>(text.back()))) {
        text.pop_back();
    }
    size_t first = 0;
    while (first < text.size() && isspace(static_cast<unsigned char>(text[first]))) {
        ++first;
    }
    if (first == text.size()) {
        line = Line{};
        return false;
    }
    istringstream stream(text.substr(first));
    string word;
    stream >> line.command;
    for (char &character : line.command) {
        character = static_cast<char>(toupper(static_cast<unsigned char>(character)));
    }
    line.tokens.clear();
    while (stream >> word) {
        line.tokens.push_back(word);
    }
    line.present = true;
    return true;
}

string engine::parse_identifier(const string &text, const string &code) {
    if (text.empty() || text.size() > MAX_IDENT) {
        throw ProtocolError(code);
    }
    for (char character : text) {
        unsigned char value = static_cast<unsigned char>(character);
        if (!(isalnum(value) || character == '_' || character == '-' || character == '.')) {
            throw ProtocolError(code);
        }
    }
    return text;
}

i64 engine::parse_integer(const string &text, i64 low, i64 high,
                          const string &code) {
    size_t start = 0;
    if (!text.empty() && text[0] == '-') {
        start = 1;
    }
    if (start == text.size()) {
        throw ProtocolError(code);
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            throw ProtocolError(code);
        }
    }
    i64 value = 0;
    try {
        value = stoll(text);
    } catch (const out_of_range &) {
        throw ProtocolError("RANGE");
    }
    if (value < low || value > high) {
        throw ProtocolError("RANGE");
    }
    return value;
}

map<string, string> engine::parse_options(
    const vector<string> &tokens, initializer_list<string> allowed) {
    map<string, string> fields;
    for (const string &token : tokens) {
        size_t position = token.find('=');
        if (position == string::npos || position == 0 ||
            position != token.rfind('=') || position + 1 == token.size()) {
            throw ProtocolError("SYNTAX");
        }
        string key = token.substr(0, position);
        for (char &character : key) {
            character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
        }
        if (find(allowed.begin(), allowed.end(), key) == allowed.end() ||
            fields.count(key) != 0) {
            throw ProtocolError("SYNTAX");
        }
        fields[key] = token.substr(position + 1);
    }
    return fields;
}

void engine::parse_exact(const vector<string> &tokens, size_t count) {
    if (tokens.size() != count) {
        throw ProtocolError("ARG");
    }
}
