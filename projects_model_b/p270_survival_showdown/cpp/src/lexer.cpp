#include "common.hpp"

using namespace std;

namespace engine {

static string trim_copy(const string &line) {
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && isspace(static_cast<unsigned char>(line[begin]))) {
        ++begin;
    }
    while (end > begin && isspace(static_cast<unsigned char>(line[end - 1]))) {
        --end;
    }
    return line.substr(begin, end - begin);
}

Lexed lex_tokenize(const string &line) {
    Lexed result;
    string body = line;
    size_t comment = body.find('#');
    if (comment != string::npos) {
        body = body.substr(0, comment);
    }
    body = trim_copy(body);
    if (body.empty()) {
        result.blank = true;
        return result;
    }
    vector<string> parts;
    istringstream stream(body);
    string piece;
    while (stream >> piece) {
        parts.push_back(piece);
    }
    if (parts.size() > 12) {
        result.error = "SYNTAX";
        return result;
    }
    result.command = parts[0];
    for (char &ch : result.command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t index = 1; index < parts.size(); ++index) {
        const string &part = parts[index];
        size_t split = part.find('=');
        if (split == string::npos || split == 0 || split + 1 == part.size()) {
            result.error = "SYNTAX";
            return result;
        }
        string key = part.substr(0, split);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (result.tokens.count(key) > 0) {
            result.error = "BAD_ARG";
            return result;
        }
        result.tokens[key] = part.substr(split + 1);
    }
    return result;
}

bool lex_int(const string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    i64 value = 0;
    for (; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value > 1000000000000000000LL) {
            return false;
        }
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool lex_ident(const string &text) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool lex_choice(const string &text, const vector<string> &allowed) {
    for (const string &word : allowed) {
        if (text == word) {
            return true;
        }
    }
    return false;
}

string lex_keys(const map<string, string> &tokens,
                initializer_list<const char *> required,
                initializer_list<const char *> optional) {
    vector<string> allowed;
    for (const char *key : required) {
        if (tokens.count(string(key)) == 0) {
            return "BAD_ARG";
        }
        allowed.push_back(string(key));
    }
    for (const char *key : optional) {
        allowed.push_back(string(key));
    }
    for (const auto &entry : tokens) {
        bool found = false;
        for (const string &key : allowed) {
            if (entry.first == key) {
                found = true;
                break;
            }
        }
        if (!found) {
            return "BAD_ARG";
        }
    }
    return "";
}

}  // namespace engine
