#include "common.hpp"
#include <cctype>
using namespace std;
using namespace engine;

namespace engine {
string statusText(Status status) {
    switch (status) {
    case Status::Ok: return "";
    case Status::BadSyntax: return "BAD_SYNTAX";
    case Status::BadArg: return "BAD_ARG";
    case Status::BadId: return "BAD_ID";
    case Status::BadKind: return "BAD_KIND";
    case Status::BadFormat: return "BAD_FORMAT";
    case Status::BadValue: return "BAD_VALUE";
    case Status::BadField: return "BAD_FIELD";
    case Status::Duplicate: return "DUPLICATE";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Empty: return "EMPTY";
    }
    return "BAD_ARG";
}
namespace lex {
vector<string> tokenize(const std::string& line) {
    vector<string> tokens;
    string token;
    for (char ch : line) {
        if (isspace(static_cast<unsigned char>(ch))) {
            if (!token.empty()) { tokens.push_back(token); token.clear(); }
        } else {
            token.push_back(ch);
        }
    }
    if (!token.empty()) tokens.push_back(token);
    return tokens;
}

bool decodeInt(const string& token, i64 low, i64 high, i64& value) {
    if (token.empty() || token.find_first_not_of("0123456789") != string::npos) return false;
    if (token.size() > 1 && token[0] == '0') return false;
    if (token.size() > 9) return false;
    value = stoll(token);
    return value >= low && value <= high;
}

bool decodeId(const string& token, string& value) {
    if (token.empty() || token.size() > 24) return false;
    for (char ch : token) {
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) return false;
    }
    value = token;
    return true;
}

bool decodeWord(const string& token, const vector<string>& allowed, string& value) {
    string lowered = token;
    for (char& ch : lowered) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (find(allowed.begin(), allowed.end(), lowered) == allowed.end()) return false;
    value = lowered;
    return true;
}

bool splitAssignment(const string& token, string& key, string& value) {
    size_t position = token.find('=');
    if (position == string::npos || position == 0 || position == token.size() - 1) return false;
    if (token.find('=', position + 1) != string::npos) return false;
    key = token.substr(0, position);
    for (char& ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    value = token.substr(position + 1);
    return true;
}
}
}
