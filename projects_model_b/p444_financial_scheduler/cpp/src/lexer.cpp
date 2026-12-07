#include "common.hpp"

using namespace std;

namespace engine {

const char *statusCode(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::BadArg: return "E_ARG";
        case Status::NotFound: return "E_NOTFOUND";
        case Status::Empty: return "E_EMPTY";
        case Status::Dup: return "E_DUP";
        case Status::Range: return "E_RANGE";
        case Status::Syntax: return "E_SYNTAX";
        case Status::Type: return "E_TYPE";
        case Status::Cmd: return "E_CMD";
    }
    return "E_CMD";
}

bool contains(const vector<string> &items, const string &value) {
    return find(items.begin(), items.end(), value) != items.end();
}

bool isComment(const string &line) {
    size_t first = 0;
    while (first < line.size() && isspace(static_cast<unsigned char>(line[first]))) {
        first += 1;
    }
    size_t last = line.size();
    while (last > first && isspace(static_cast<unsigned char>(line[last - 1]))) {
        last -= 1;
    }
    if (first == last) return true;
    return line[first] == '#';
}

Status tokenize(const string &line, vector<string> &tokens) {
    tokens.clear();
    if (line.size() > static_cast<size_t>(MAX_LINE)) return Status::Syntax;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (start < index) tokens.push_back(line.substr(start, index - start));
    }
    if (tokens.empty() || tokens.size() > MAX_TOKENS) return Status::Syntax;
    return Status::Ok;
}

Status splitPair(const string &token, string &key, string &value) {
    size_t at = token.find('=');
    if (at == string::npos || at == 0 || at + 1 >= token.size()) return Status::Syntax;
    if (token.find('=', at + 1) != string::npos) return Status::Syntax;
    key = token.substr(0, at);
    value = token.substr(at + 1);
    for (char item : key) {
        if (item < 'a' || item > 'z') return Status::Syntax;
    }
    for (char item : value) {
        unsigned char raw = static_cast<unsigned char>(item);
        if (raw < 32 || raw > 126) return Status::Syntax;
    }
    return Status::Ok;
}

Status collectPairs(const vector<string> &tokens, Pairs &pairs) {
    pairs.values.clear();
    for (const string &token : tokens) {
        string key;
        string value;
        Status code = splitPair(token, key, value);
        if (code != Status::Ok) return code;
        if (pairs.values.count(key) != 0) return Status::Syntax;
        pairs.values[key] = value;
    }
    return Status::Ok;
}

Status decodeInt(const string &text, i64 &out) {
    out = 0;
    if (text.empty()) return Status::Type;
    bool negative = text[0] == '-';
    string body = negative ? text.substr(1) : text;
    if (body.empty()) return Status::Type;
    for (char item : body) {
        if (item < '0' || item > '9') return Status::Type;
    }
    size_t first = body.find_first_not_of('0');
    string normalized = first == string::npos ? "0" : body.substr(first);
    const string limit = negative ? "9223372036854775808" : "9223372036854775807";
    if (normalized.size() > 19) return Status::Range;
    if (normalized.size() == 19 && normalized > limit) return Status::Range;
    unsigned long long magnitude = stoull(normalized);
    if (negative) {
        if (magnitude == 9223372036854775808ULL) out = LLONG_MIN;
        else out = -static_cast<i64>(magnitude);
    } else {
        out = static_cast<i64>(magnitude);
    }
    return Status::Ok;
}

static bool startsLetter(const string &text) {
    if (text.empty()) return false;
    char head = text[0];
    return (head >= 'a' && head <= 'z') || (head >= 'A' && head <= 'Z');
}

static bool tailAllowed(const string &text, const string &extra) {
    for (size_t index = 1; index < text.size(); index += 1) {
        char item = text[index];
        bool letter = (item >= 'a' && item <= 'z') || (item >= 'A' && item <= 'Z');
        bool digit = item >= '0' && item <= '9';
        if (!letter && !digit && extra.find(item) == string::npos) return false;
    }
    return true;
}

bool validId(const string &text) {
    if (text.size() < 1 || text.size() > ID_MAX) return false;
    return startsLetter(text) && tailAllowed(text, "_");
}

bool validName(const string &text) {
    if (text.size() < 1 || text.size() > NAME_LEN_MAX) return false;
    return startsLetter(text) && tailAllowed(text, "_-.");
}

bool missingKeys(const Pairs &pairs, const vector<string> &required) {
    for (const string &key : required) {
        if (!pairs.has(key)) return true;
    }
    return false;
}

} // namespace engine
