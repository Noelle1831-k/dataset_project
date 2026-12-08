#include "common.hpp"

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <climits>
#include <cstdlib>
#include <sstream>

using namespace std;

namespace engine {

static bool ascii_key_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
           ch == '_';
}

vector<string> lex_split_line(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        if (token.size() > 64 || tokens.size() >= 32) throw CliError("SYNTAX");
        tokens.push_back(token);
    }
    return tokens;
}

i64 lex_int(const string &text, i64 low, i64 high) {
    if (text.empty()) throw CliError("SYNTAX");
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start == text.size()) throw CliError("SYNTAX");
    for (size_t index = start; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') throw CliError("SYNTAX");
    }
    if (text.size() - start > 18) throw CliError("RANGE");
    errno = 0;
    char *end = nullptr;
    long long value = strtoll(text.c_str(), &end, 10);
    if (errno == ERANGE || end == nullptr || *end != '\0' ||
        value < low || value > high) {
        throw CliError("RANGE");
    }
    return static_cast<i64>(value);
}

vector<Pair> lex_assignments(const vector<string> &tokens) {
    vector<Pair> pairs;
    for (const string &token : tokens) {
        size_t equal = token.find('=');
        if (equal == string::npos || token.find('=', equal + 1) != string::npos ||
            equal == 0 || equal + 1 == token.size()) {
            throw CliError("SYNTAX");
        }
        string key = token.substr(0, equal);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
            if (!ascii_key_char(ch)) throw CliError("SYNTAX");
        }
        pairs.push_back({key, token.substr(equal + 1)});
    }
    return pairs;
}

Predicate lex_predicate(const string &token) {
    const vector<string> operators = {"==", "!=", "<=", ">=", "<", ">", "="};
    size_t cut = string::npos;
    string found;
    for (const string &op : operators) {
        size_t position = token.find(op);
        if (position != string::npos && position > 0 &&
            (cut == string::npos || position < cut)) {
            cut = position;
            found = op;
        }
    }
    if (cut == string::npos) throw CliError("SYNTAX");
    string field = token.substr(0, cut);
    string value = token.substr(cut + found.size());
    for (char &ch : field) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (field.empty() || value.empty()) throw CliError("SYNTAX");
    if (found == "=") found = "==";
    return {field, found, value};
}

bool lex_valid_id(const string &track_id) {
    if (track_id.empty() || track_id.size() > 16) return false;
    for (char ch : track_id) {
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
              (ch >= '0' && ch <= '9') || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

string lex_upper(const string &token) {
    string result = token;
    for (char &ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

}
