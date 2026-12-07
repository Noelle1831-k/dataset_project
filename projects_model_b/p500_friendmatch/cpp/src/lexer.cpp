#include "common.hpp"
using namespace std;
namespace engine {
vector<string> tokenize(const string& line) {
    vector<string> tokens;
    string token;
    for (char ch : line) {
        if (isspace(static_cast<unsigned char>(ch))) {
            if (!token.empty()) { tokens.push_back(token); token.clear(); }
        } else { token.push_back(ch); }
    }
    if (!token.empty()) tokens.push_back(token);
    return tokens;
}
string decode_word(const string& text, int low, int high) {
    string word = text;
    for (char& ch : word) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (static_cast<int>(word.size()) < low || static_cast<int>(word.size()) > high)
        throw LexError("BAD_ARG");
    for (char ch : word) {
        if (!(islower(static_cast<unsigned char>(ch)) || isdigit(static_cast<unsigned char>(ch)) || ch == '-'))
            throw LexError("BAD_ARG");
    }
    return word;
}
string decode_id(const string& text) {
    if (text.size() < 2 || text.size() > 12) throw LexError("BAD_ARG");
    for (char ch : text) {
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_')) throw LexError("BAD_ARG");
    }
    return text;
}
int decode_int(const string& text, int low, int high) {
    if (text.empty() || text.size() > 6) throw LexError("BAD_ARG");
    for (char ch : text) if (!isdigit(static_cast<unsigned char>(ch))) throw LexError("BAD_ARG");
    int value = 0;
    for (char ch : text) value = value * 10 + (ch - '0');
    if (value < low || value > high) throw LexError("BAD_ARG");
    return value;
}
vector<string> decode_interests(const string& text) {
    vector<string> values;
    string item;
    for (std::size_t index = 0; index <= text.size(); ++index) {
        if (index == text.size() || text[index] == ',') {
            if (item.empty()) throw LexError("BAD_ARG");
            string value = decode_word(item);
            if (find(values.begin(), values.end(), value) != values.end()) throw LexError("BAD_ARG");
            values.push_back(value);
            item.clear();
        } else { item.push_back(text[index]); }
    }
    if (values.empty() || values.size() > 8) throw LexError("BAD_ARG");
    return values;
}
void require_arity(const vector<string>& args, size_t count) {
    if (args.size() != count) throw LexError("BAD_ARG");
}
}
