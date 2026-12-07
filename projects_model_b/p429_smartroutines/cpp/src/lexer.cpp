#include "common.hpp"

using namespace std;

namespace engine {

vector<string> lex_tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool lex_parse_int(const string &text, i64 &out) {
    size_t start = 0;
    if (!text.empty() && (text[0] == '+' || text[0] == '-')) {
        start = 1;
    }
    if (start >= text.size() || text.size() - start > 9) {
        return false;
    }
    for (size_t i = start; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) {
            return false;
        }
    }
    out = strtoll(text.c_str(), nullptr, 10);
    return true;
}

string lex_parse_id(const string &text) {
    if (text.empty() || text.size() > 16) {
        return "";
    }
    string lower;
    for (char ch : text) {
        char folded = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (!(isalnum(static_cast<unsigned char>(folded)) || folded == '_')) {
            return "";
        }
        lower.push_back(folded);
    }
    return lower;
}

string lex_parse_enum(const string &text, const vector<string> &allowed) {
    string lower;
    for (char ch : text) {
        lower.push_back(static_cast<char>(tolower(static_cast<unsigned char>(ch))));
    }
    for (const string &candidate : allowed) {
        if (candidate == lower) {
            return lower;
        }
    }
    return "";
}

string lex_parse_name(const string &text) {
    if (text.empty() || text.size() > 24) {
        return "";
    }
    for (char ch : text) {
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) {
            return "";
        }
    }
    return text;
}

bool lex_in_range(i64 value, i64 low, i64 high) {
    return value >= low && value <= high;
}

}  // namespace engine
