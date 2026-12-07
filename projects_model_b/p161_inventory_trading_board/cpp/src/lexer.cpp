#include "common.hpp"

namespace engine {
using namespace std;

vector<string> lex_tokenize(const string &line) {
    // Stream extraction treats every C-locale whitespace byte as a separator.
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool lex_valid_id(const string &tok) {
    // Identifiers are short ASCII words shared verbatim by every port.
    if (tok.empty() || tok.size() > 15) {
        return false;
    }
    for (char ch : tok) {
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

Status lex_decode_uint(const string &tok, i64 low, i64 high, i64 &out) {
    // Strict base-10 decode with an explicit inclusive bound.
    if (tok.empty() || tok.size() > 12) {
        return Status::BadArg;
    }
    i64 total = 0;
    for (char ch : tok) {
        if (ch < '0' || ch > '9') {
            return Status::BadArg;
        }
        total = total * 10 + static_cast<i64>(ch - '0');
        if (total > high) {
            return Status::BadArg;
        }
    }
    if (total < low) {
        return Status::BadArg;
    }
    out = total;
    return Status::Ok;
}

string lex_upper(const string &tok) {
    // ASCII-only command normalisation keeps parity with all other ports.
    string out = tok;
    for (char &ch : out) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 32);
        }
    }
    return out;
}

}  // namespace engine
