#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool isDigitChar(char ch) {
    return ch >= '0' && ch <= '9';
}

bool isNameChar(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
           isDigitChar(ch) || ch == '_' || ch == '-';
}

char lowerChar(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return static_cast<char>(ch - 'A' + 'a');
    }
    return ch;
}

char upperChar(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return static_cast<char>(ch - 'a' + 'A');
    }
    return ch;
}

}  // namespace

string engine::lowerText(string text) {
    for (size_t index = 0; index < text.size(); ++index) {
        text[index] = lowerChar(text[index]);
    }
    return text;
}

string engine::upperText(string text) {
    for (size_t index = 0; index < text.size(); ++index) {
        text[index] = upperChar(text[index]);
    }
    return text;
}

Command engine::decodeLine(const string &line) {
    istringstream stream(line);
    vector<string> argv;
    string token;
    while (stream >> token) {
        argv.push_back(token);
    }
    if (argv.empty()) {
        throw LexError("EMPTY");
    }
    Command command;
    command.verb = upperText(argv[0]);
    command.args.assign(argv.begin() + 1, argv.end());
    return command;
}

i64 engine::parseIntToken(const string &text, i64 low, i64 high) {
    if (text.empty()) {
        throw LexError("SYNTAX");
    }
    size_t pos = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        pos = 1;
    }
    if (pos == text.size() || text.size() - pos > 12) {
        throw LexError("SYNTAX");
    }
    i64 value = 0;
    for (size_t index = pos; index < text.size(); ++index) {
        if (!isDigitChar(text[index])) {
            throw LexError("SYNTAX");
        }
        value = value * 10 + (text[index] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw LexError("RANGE");
    }
    return value;
}

string engine::parseName(const string &text) {
    if (text.size() < 1 || text.size() > 20) {
        throw LexError("SYNTAX");
    }
    for (size_t index = 0; index < text.size(); ++index) {
        if (!isNameChar(text[index])) {
            throw LexError("SYNTAX");
        }
    }
    return text;
}

string engine::parseKeyword(const string &text, const vector<string> &allowed) {
    string key = lowerText(text);
    if (find(allowed.begin(), allowed.end(), key) == allowed.end()) {
        throw LexError("ARG");
    }
    return key;
}

bool engine::hasKey(const Options &opts, const string &key) {
    for (const auto &entry : opts) {
        if (entry.first == key) {
            return true;
        }
    }
    return false;
}

string engine::optionValue(const Options &opts, const string &key) {
    for (const auto &entry : opts) {
        if (entry.first == key) {
            return entry.second;
        }
    }
    return "";
}

Options engine::splitOptions(const vector<string> &tokens,
                             const vector<string> &allowed) {
    Options opts;
    for (const string &token : tokens) {
        size_t pos = token.find('=');
        if (pos == string::npos || token.find('=', pos + 1) != string::npos) {
            throw LexError("SYNTAX");
        }
        string key = lowerText(token.substr(0, pos));
        string raw = token.substr(pos + 1);
        if (find(allowed.begin(), allowed.end(), key) == allowed.end() ||
            raw.empty()) {
            throw LexError("ARG");
        }
        if (hasKey(opts, key)) {
            throw LexError("DUP");
        }
        opts.emplace_back(key, raw);
    }
    return opts;
}
