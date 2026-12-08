#include "common.hpp"

#include <cctype>

using namespace std;

namespace engine {

void fail(const string& code, Status status) {
    throw ProtocolError{status, code};
}

vector<string> tokenize(const string& line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

i64 decode_uint(const string& token, i64 low, i64 high) {
    if (token.empty() || token.size() > 6) {
        fail("BAD_NUMBER");
    }
    for (char ch : token) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            fail("BAD_NUMBER");
        }
    }
    i64 value = stoll(token);
    if (value < low || value > high) {
        fail("BAD_NUMBER");
    }
    return value;
}

string decode_id(const string& token) {
    if (token.empty() || token.size() > 8 || token == "-") {
        fail("BAD_ID");
    }
    for (char ch : token) {
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!upper && !digit && ch != '-') {
            fail("BAD_ID");
        }
    }
    return token;
}

string decode_front(const string& token) {
    if (token.empty() || token.size() > 6) {
        fail("BAD_FRONT");
    }
    for (char ch : token) {
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!upper && !digit) {
            fail("BAD_FRONT");
        }
    }
    return token;
}

string decode_kind(const string& token) {
    if (!valid_kind(token)) {
        fail("BAD_KIND");
    }
    return token;
}

map<string, string> decode_pairs(const vector<string>& tokens) {
    map<string, string> pairs;
    for (const string& token : tokens) {
        size_t pos = token.find('=');
        if (pos == string::npos || pos == 0 || pos + 1 == token.size()) {
            fail("BAD_FILTER");
        }
        string key = token.substr(0, pos);
        string value = token.substr(pos + 1);
        if (pairs.count(key) > 0) {
            fail("BAD_FILTER");
        }
        pairs[key] = value;
    }
    return pairs;
}

}  // namespace engine
