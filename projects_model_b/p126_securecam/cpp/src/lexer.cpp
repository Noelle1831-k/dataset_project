#include "common.hpp"

using namespace std;

namespace engine {
namespace lex {

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    for (char ch : line) {
        if (isspace(static_cast<unsigned char>(ch))) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

string upperAscii(const string &text) {
    string result = text;
    for (char &ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

bool parseInteger(const string &token, i64 &value) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (start == token.size()) {
        return false;
    }
    i64 parsed = 0;
    for (size_t i = start; i < token.size(); ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
        parsed = parsed * 10 + (token[i] - '0');
    }
    if (parsed > 1000000000LL) {
        return false;
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool cleanId(const string &token, string &value) {
    value = token;
    for (char &ch : value) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (value.empty() || value.size() > 16) {
        return false;
    }
    for (char ch : value) {
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '-' && ch != '_') {
            return false;
        }
    }
    return true;
}

bool cleanZone(const string &token, string &value) {
    value = token;
    for (char &ch : value) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (value.empty() || value.size() > 12) {
        return false;
    }
    for (char ch : value) {
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '-') {
            return false;
        }
    }
    return true;
}

bool commandParts(const string &line, string &command,
                  vector<string> &args) {
    args = tokenize(line);
    if (args.empty()) {
        return false;
    }
    command = upperAscii(args.front());
    args.erase(args.begin());
    return true;
}

PairResult parsePairs(const vector<string> &tokens,
                      const vector<string> &allowed) {
    PairResult result;
    for (const string &token : tokens) {
        size_t equals = token.find('=');
        if (equals == string::npos || equals != token.rfind('=') ||
            equals + 1 == token.size()) {
            result.ok = false;
            result.error = "BAD_KEY";
            return result;
        }
        string key = token.substr(0, equals);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        bool known = false;
        for (const string &item : allowed) {
            if (item == key) {
                known = true;
                break;
            }
        }
        if (!known || result.pairs.count(key) != 0) {
            result.ok = false;
            result.error = "BAD_KEY";
            return result;
        }
        result.pairs[key] = token.substr(equals + 1);
    }
    return result;
}

} // namespace lex
} // namespace engine
