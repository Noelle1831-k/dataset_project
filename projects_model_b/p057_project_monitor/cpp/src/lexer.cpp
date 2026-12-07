#include "common.hpp"
using namespace std;

namespace engine {

void fail(const string &code) { throw CommandError(code); }

vector<string> tokenizeLine(const string &line) {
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

i64 decodeInt(const string &token, i64 low, i64 high) {
    if (token.empty()) {
        fail("INT");
    }
    i64 value = 0;
    const char *begin = token.data();
    const char *end = begin + token.size();
    auto result = from_chars(begin, end, value);
    if (result.ec != errc() || result.ptr != end) {
        fail("INT");
    }
    if (value < low || value > high) {
        fail("RANGE");
    }
    return value;
}

string decodeId(const string &token) {
    if (token.empty() || token.size() > 24) {
        fail("ID");
    }
    for (char ch : token) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            fail("ID");
        }
    }
    return token;
}

map<string, string> decodePairs(const vector<string> &tokens,
                                const vector<string> &allowed) {
    map<string, string> pairs;
    for (const string &token : tokens) {
        size_t split = token.find('=');
        if (split == string::npos) {
            fail("SYNTAX");
        }
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        if (find(allowed.begin(), allowed.end(), key) == allowed.end() ||
            pairs.count(key) != 0) {
            fail("FILTER_ARG");
        }
        pairs[key] = value;
    }
    return pairs;
}

string decodeEnum(const string &token, const vector<string> &choices) {
    string value = token;
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    if (find(choices.begin(), choices.end(), value) == choices.end()) {
        fail("VALUE");
    }
    return value;
}

}  // namespace engine
