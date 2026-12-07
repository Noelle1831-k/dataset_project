#include "common.hpp"

using namespace std;
using namespace engine;

string engine::lower_text(const string &value) {
    string result = value;
    for (char &ch : result) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    return result;
}

string engine::upper_text(const string &value) {
    string result = value;
    for (char &ch : result) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return result;
}

vector<string> engine::tokenize(const string &raw) {
    vector<string> tokens;
    istringstream stream(raw);
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

bool engine::parse_int(const string &text, i64 &value) {
    if (text.empty()) return false;
    size_t pos = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        pos = 1;
    }
    if (pos == text.size()) return false;
    unsigned long long magnitude = 0;
    const unsigned long long ceiling = 9223372036854775807ULL;
    for (; pos < text.size(); ++pos) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') return false;
        unsigned digit = static_cast<unsigned>(ch - '0');
        if (magnitude > (ceiling - digit) / 10ULL) return false;
        magnitude = magnitude * 10ULL + digit;
    }
    i64 signed_value = static_cast<i64>(magnitude);
    value = negative ? -signed_value : signed_value;
    return true;
}

bool engine::parse_range(const string &text, i64 lower, i64 upper, i64 &value) {
    if (!parse_int(text, value)) return false;
    return value >= lower && value <= upper;
}

Pairs engine::parse_pairs(const vector<string> &tokens,
                          const set<string> &allowed) {
    Pairs pairs;
    for (const string &token : tokens) {
        size_t split = token.find('=');
        if (split == string::npos || split == 0 || split + 1 == token.size()) {
            throw ProtocolError("SYNTAX");
        }
        string key = lower_text(token.substr(0, split));
        string value = token.substr(split + 1);
        if (allowed.find(key) == allowed.end() || pairs.count(key) != 0) {
            throw ProtocolError("KEY");
        }
        pairs[key] = value;
    }
    return pairs;
}
