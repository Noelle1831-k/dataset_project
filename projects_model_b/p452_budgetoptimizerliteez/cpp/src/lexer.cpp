#include "common.hpp"

using namespace std;
using namespace engine;

string engine::lex_upper(const string &text) {
    string result = text;
    for (char &ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

vector<string> engine::lex_tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::lex_parse_id(const string &text, string &output, Status &status) {
    if (text.empty() || text.size() > 24) {
        status = Status::BadArg;
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            status = Status::BadArg;
            return false;
        }
    }
    output = text;
    return true;
}

bool engine::lex_parse_category(const string &text, string &output, Status &status) {
    if (text.empty() || text.size() > 16) {
        status = Status::BadArg;
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            status = Status::BadArg;
            return false;
        }
    }
    output = text;
    return true;
}

bool engine::lex_parse_uint(const string &text, i64 maximum, i64 &output, Status &status) {
    if (text.empty()) {
        status = Status::BadArg;
        return false;
    }
    i64 value = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            status = Status::BadArg;
            return false;
        }
        i64 digit = static_cast<i64>(ch - '0');
        if (value > (maximum - digit) / 10) {
            status = Status::BadArg;
            return false;
        }
        value = value * 10 + digit;
    }
    output = value;
    return true;
}

bool engine::lex_parse_args(const vector<string> &tokens,
                            initializer_list<const char *> allowed,
                            map<string, string> &output, Status &status) {
    for (const string &token : tokens) {
        size_t equals = token.find('=');
        if (equals == 0 || equals == string::npos ||
                (equals + 1 < token.size() && token.find('=', equals + 1) != string::npos)) {
            status = Status::Syntax;
            return false;
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        bool known = false;
        for (const char *candidate : allowed) {
            if (key == candidate) {
                known = true;
                break;
            }
        }
        if (!known || output.find(key) != output.end()) {
            status = Status::Syntax;
            return false;
        }
        output[key] = value;
    }
    return true;
}

bool engine::lex_require(const map<string, string> &args,
                         initializer_list<const char *> keys, Status &status) {
    for (const char *key : keys) {
        if (args.find(key) == args.end()) {
            status = Status::BadArg;
            return false;
        }
    }
    return true;
}
