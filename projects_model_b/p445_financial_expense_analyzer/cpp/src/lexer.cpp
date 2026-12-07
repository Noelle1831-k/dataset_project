#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

vector<Token> lex_tokenize(const string &line) {
    vector<Token> tokens;
    istringstream stream(line);
    string part;
    int index = 0;
    while (stream >> part) {
        tokens.push_back(Token{part, index});
        index += 1;
    }
    return tokens;
}

bool lex_valid_ident(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        bool okay = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
                    || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!okay) {
            return false;
        }
    }
    return true;
}

bool lex_valid_category(const string &text) {
    if (text.empty() || text.size() > 16 || text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    for (char ch : text) {
        bool okay = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9')
                    || ch == '_' || ch == '-';
        if (!okay) {
            return false;
        }
    }
    return true;
}

IntResult lex_int(const Token &token, i64 low, i64 high, const string &range_error) {
    const string &text = token.text;
    size_t start = 0;
    if (!text.empty() && text[0] == '-') {
        start = 1;
    }
    if (start >= text.size()) {
        return IntResult{false, 0, "ERR BAD_AMOUNT"};
    }
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return IntResult{false, 0, "ERR BAD_AMOUNT"};
        }
    }
    try {
        i64 value = stoll(text);
        if (value < low || value > high) {
            return IntResult{false, 0, range_error};
        }
        return IntResult{true, value, ""};
    } catch (const exception &) {
        return IntResult{false, 0, range_error};
    }
}

IntResult lex_positive(const Token &token, i64 high, const string &range_error) {
    return lex_int(token, 0, high, range_error);
}

IntResult lex_ident(const Token &token) {
    if (!lex_valid_ident(token.text)) {
        return IntResult{false, 0, "ERR BAD_ID"};
    }
    return IntResult{true, 0, ""};
}

IntResult lex_category(const Token &token) {
    if (!lex_valid_category(token.text)) {
        return IntResult{false, 0, "ERR BAD_CATEGORY"};
    }
    return IntResult{true, 0, ""};
}

}  // namespace engine
