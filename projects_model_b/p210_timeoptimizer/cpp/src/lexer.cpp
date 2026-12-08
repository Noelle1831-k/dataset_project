#include "common.hpp"

namespace engine {

using namespace std;

bool lex_decode_id(const std::string &text, string &out) {
    if (text.empty() || text.size() > 16) return false;
    for (unsigned char ch : text) {
        if (!isalnum(ch) && ch != '_') return false;
    }
    out = text;
    return true;
}

bool lex_decode_int(const std::string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) return false;
    for (unsigned char ch : text) {
        if (!isdigit(ch)) return false;
    }
    try {
        size_t used = 0;
        i64 value = stoll(text, &used);
        if (used != text.size() || value < low || value > high) return false;
        out = value;
        return true;
    } catch (const exception &) {
        return false;
    }
}

int lex_decode_flag(const std::string &text) {
    if (text == "0") return 0;
    if (text == "1") return 1;
    return -1;
}

bool lex_decode_deps(const std::string &text, vector<string> &out) {
    out.clear();
    if (text == "-") return true;
    if (text.empty()) return false;
    stringstream stream(text);
    string item;
    while (getline(stream, item, ',')) {
        string ident;
        if (!lex_decode_id(item, ident)) return false;
        if (find(out.begin(), out.end(), ident) != out.end()) return false;
        out.push_back(ident);
        if (out.size() > static_cast<size_t>(MAX_DEPS)) return false;
    }
    return !out.empty();
}

ParseResult lex_parse_line(const string &line) {
    ParseResult result;
    stringstream stream(line);
    string token;
    if (!(stream >> token)) return result;
    for (char &ch : token) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    result.cmd = token;
    while (stream >> token) {
        size_t eq = token.find('=');
        if (eq == string::npos || eq == 0 || eq == token.size() - 1 ||
            token.find('=', eq + 1) != string::npos) {
            result.error = "SYNTAX";
            return result;
        }
        string key = token.substr(0, eq);
        for (char &ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (result.values.count(key) > 0) {
            result.error = "SYNTAX";
            return result;
        }
        result.values[key] = token.substr(eq + 1);
    }
    return result;
}

}  // namespace engine
