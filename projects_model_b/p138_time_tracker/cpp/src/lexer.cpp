#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool asciiAlnum(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
           (ch >= '0' && ch <= '9');
}

bool safeChar(char ch) {
    return asciiAlnum(ch) || ch == '_' || ch == '-' || ch == '.';
}

bool tokenShape(const string& token, size_t limit, bool allowPeriod) {
    if (token.empty() || token.size() > limit) {
        return false;
    }
    for (char ch : token) {
        bool ok = allowPeriod ? safeChar(ch)
                              : (asciiAlnum(ch) || ch == '_' || ch == '-');
        if (!ok) {
            return false;
        }
    }
    return true;
}
}  // namespace

bool lex::splitLine(const string& raw, LexLine& out) {
    out.tokens.clear();
    size_t first = raw.find_first_not_of(" \t\r\n\v\f");
    if (first == string::npos) {
        return true;
    }
    size_t last = raw.find_last_not_of(" \t\r\n\v\f");
    istringstream stream(raw.substr(first, last - first + 1));
    string token;
    while (stream >> token) {
        if (token.size() > kMaxTokenLength ||
            out.tokens.size() >= kMaxTokens) {
            return false;
        }
        out.tokens.push_back(token);
    }
    return true;
}

bool lex::parseUInt(const string& token, i64 limit, i64& out) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    i64 value = 0;
    for (char ch : token) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    if (value > limit) {
        return false;
    }
    out = value;
    return true;
}

bool lex::validId(const string& token) {
    return token != "ALL" && tokenShape(token, kMaxIdLength, false);
}

bool lex::validCategory(const string& token) {
    return token != "ALL" && tokenShape(token, kMaxCategoryLength, false);
}

bool lex::validName(const string& token) {
    return tokenShape(token, kMaxNameLength, true);
}

bool lex::isUppercaseCommand(const string& token) {
    if (token.empty()) {
        return false;
    }
    for (char ch : token) {
        if (ch < 'A' || ch > 'Z') {
            return false;
        }
    }
    return true;
}
