#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

string engine::command_of(const vector<string> &tokens) {
    if (tokens.empty()) {
        throw ProtocolError("SYNTAX");
    }
    string head = tokens[0];
    for (char ch : head) {
        if (ch < 'A' || ch > 'Z') {
            if (ch < 'a' || ch > 'z') {
                throw ProtocolError("SYNTAX");
            }
        }
    }
    for (char &ch : head) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return head;
}

static bool word_char(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
           (ch >= '0' && ch <= '9') || ch == '_';
}

static string decode_word(const string &token, size_t maximum, const string &code) {
    if (token.empty() || token.size() > maximum) {
        throw ProtocolError(code);
    }
    string result;
    result.reserve(token.size());
    for (char ch : token) {
        if (!word_char(ch)) {
            throw ProtocolError(code);
        }
        result.push_back(static_cast<char>(tolower(static_cast<unsigned char>(ch))));
    }
    return result;
}

string engine::decode_id(const string &token) {
    return decode_word(token, 16, "BAD_ID");
}

string engine::decode_category(const string &token) {
    return decode_word(token, 20, "BAD_CATEGORY");
}

i64 engine::decode_int(const string &token, i64 low, i64 high, const string &code) {
    if (token.empty() || token.size() > 10) {
        throw ProtocolError(code);
    }
    for (char ch : token) {
        if (ch < '0' || ch > '9') {
            throw ProtocolError(code);
        }
    }
    i64 value = 0;
    for (char ch : token) {
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    if (value < low || value > high) {
        throw ProtocolError(code);
    }
    return value;
}

i64 engine::decode_amount(const string &token) {
    return decode_int(token, 0, 1000000000LL, "BAD_AMOUNT");
}

i64 engine::decode_steps(const string &token) {
    return decode_int(token, 1, 1000, "BAD_STEPS");
}

i64 engine::decode_k(const string &token) {
    return decode_int(token, 1, 10000, "BAD_K");
}
