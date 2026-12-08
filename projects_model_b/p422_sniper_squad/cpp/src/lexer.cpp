#include "common.hpp"
#include <cctype>
#include <limits>
#include <sstream>

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    istringstream stream(line);
    vector<string> pieces;
    string token;
    while (stream >> token) {
        pieces.push_back(token);
    }
    return pieces;
}

KeyMap engine::parseKv(const vector<string> &tokens) {
    KeyMap pairs;
    for (const string &token : tokens) {
        size_t first = token.find('=');
        if (first == string::npos || first == 0 || first + 1 == token.size() ||
            token.find('=', first + 1) != string::npos) {
            fail("syntax");
        }
        string key = token.substr(0, first);
        if (pairs.count(key) != 0) {
            fail("syntax");
        }
        pairs[key] = token.substr(first + 1);
    }
    return pairs;
}

i64 engine::boundedInt(const string &text, i64 low, i64 high) {
    size_t start = (!text.empty() && text[0] == '-') ? 1 : 0;
    if (start >= text.size()) {
        fail("syntax");
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            fail("syntax");
        }
    }
    try {
        i64 value = stoll(text);
        if (value < low || value > high) {
            fail("range");
        }
        return value;
    } catch (const out_of_range &) {
        fail("range");
    }
}

string engine::tokenId(const string &text) {
    if (text.empty() || text.size() > 16) {
        fail("range");
    }
    for (char character : text) {
        if (!(isalnum(static_cast<unsigned char>(character)) || character == '_')) {
            fail("syntax");
        }
    }
    return text;
}

void engine::checkKeys(const KeyMap &pairs, initializer_list<const char *> required,
                       initializer_list<const char *> optional) {
    for (const auto &entry : pairs) {
        bool known = false;
        for (const char *name : required) {
            if (entry.first == name) known = true;
        }
        for (const char *name : optional) {
            if (entry.first == name) known = true;
        }
        if (!known) fail("syntax");
    }
    for (const char *name : required) {
        if (pairs.count(name) == 0) fail("syntax");
    }
}
