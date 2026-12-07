#include "common.hpp"
#include <cctype>
#include <initializer_list>

namespace engine {
using namespace std;

static bool is_integer_text(const string &raw) {
    if (raw.empty() || raw == "-") return false;
    size_t start = raw[0] == '-' ? 1 : 0;
    for (size_t i = start; i < raw.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(raw[i]))) return false;
    }
    return true;
}

Tokenized tokenize(const string &line) {
    string text = line;
    while (!text.empty() && isspace(static_cast<unsigned char>(text.front()))) text.erase(text.begin());
    while (!text.empty() && isspace(static_cast<unsigned char>(text.back()))) text.pop_back();
    if (text.empty() || text.size() > 512) throw LexError(Status::Syntax);
    for (char ch : text) {
        if (static_cast<unsigned char>(ch) > 127) throw LexError(Status::Syntax);
    }
    istringstream stream(text);
    Tokenized out;
    string word;
    stream >> out.command;
    for (char &ch : out.command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    while (stream >> word) {
        size_t first = word.find('=');
        if (first == string::npos || word.find('=', first + 1) != string::npos ||
            first == 0 || first + 1 == word.size()) {
            throw LexError(Status::Syntax);
        }
        string key = word.substr(0, first);
        if (out.pairs.count(key)) throw LexError(Status::Syntax);
        out.pairs[key] = word.substr(first + 1);
    }
    return out;
}

void require_keys(const Tokenized &input, initializer_list<const char *> names) {
    if (input.pairs.size() != names.size()) throw LexError(Status::BadArg);
    for (const char *name : names) {
        if (input.pairs.count(string(name)) == 0) throw LexError(Status::BadArg);
    }
}

int parse_integer(const Tokenized &input, const string &key, int low, int high) {
    auto it = input.pairs.find(key);
    if (it == input.pairs.end() || !is_integer_text(it->second)) throw LexError(Status::BadArg);
    long long value = 0;
    try {
        value = stoll(it->second);
    } catch (...) {
        throw LexError(Status::BadArg);
    }
    if (value < low || value > high) throw LexError(Status::BadArg);
    return static_cast<int>(value);
}

bool valid_id(const string &value) {
    if (value.size() < 1 || value.size() > 12) return false;
    for (char ch : value) {
        if (static_cast<unsigned char>(ch) > 127 ||
            !isalnum(static_cast<unsigned char>(ch))) return false;
    }
    return true;
}

bool valid_word(const string &value, size_t minimum) {
    if (value.size() < minimum || value.size() > 20) return false;
    for (char ch : value) {
        if (ch < 'a' || ch > 'z') return false;
    }
    return true;
}

string status_code(Status status) {
    if (status == Status::Syntax) return "SYNTAX";
    if (status == Status::NotFound) return "NOT_FOUND";
    if (status == Status::Empty) return "EMPTY";
    if (status == Status::Duplicate) return "DUPLICATE";
    return "ARG";
}
}
