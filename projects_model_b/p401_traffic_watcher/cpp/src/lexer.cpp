#include "common.hpp"

namespace engine {
using namespace std;

string statusText(Status code) {
    switch (code) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Duplicate: return "DUP";
        case Status::Range: return "RANGE";
        case Status::Syntax: return "SYNTAX";
        default: return "SYNTAX";
    }
}

static bool asciiLetter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool asciiDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool wordChar(char ch) {
    return asciiLetter(ch) || asciiDigit(ch);
}

static bool idChar(char ch) {
    return wordChar(ch) || ch == '_' || ch == '.' || ch == ':' || ch == '-';
}

static string trimText(const string &text) {
    size_t first = 0;
    while (first < text.size() &&
           (text[first] == ' ' || text[first] == '\t' ||
            text[first] == '\r' || text[first] == '\n')) {
        ++first;
    }
    size_t last = text.size();
    while (last > first &&
           (text[last - 1] == ' ' || text[last - 1] == '\t' ||
            text[last - 1] == '\r' || text[last - 1] == '\n')) {
        --last;
    }
    return text.substr(first, last - first);
}

string upperAscii(const string &text) {
    string out = text;
    for (char &ch : out) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return out;
}

string lowerAscii(const string &text) {
    string out = text;
    for (char &ch : out) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return out;
}

bool parseLine(const string &text, ParsedLine &parsed) {
    parsed = ParsedLine{};
    string clean = trimText(text);
    if (clean.empty()) {
        parsed.blank = true;
        return false;
    }
    istringstream stream(clean);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    string verb = upperAscii(tokens[0]);
    if (verb.empty() || !asciiLetter(verb[0])) {
        throw ProtocolError(Status::Syntax);
    }
    for (char ch : verb) {
        if (!wordChar(ch)) {
            throw ProtocolError(Status::Syntax);
        }
    }
    map<string, string> params;
    for (size_t index = 1; index < tokens.size(); ++index) {
        size_t split = tokens[index].find('=');
        if (split == string::npos || split == 0 ||
            split + 1 == tokens[index].size()) {
            throw ProtocolError(Status::Syntax);
        }
        string key = lowerAscii(tokens[index].substr(0, split));
        string value = tokens[index].substr(split + 1);
        if (params.find(key) != params.end()) {
            throw ProtocolError(Status::Syntax);
        }
        params[key] = value;
    }
    parsed.verb = verb;
    parsed.params = params;
    return true;
}

void ensureKeys(const map<string, string> &params,
                const set<string> &allowed) {
    for (const auto &entry : params) {
        if (allowed.find(entry.first) == allowed.end()) {
            throw ProtocolError(Status::BadArg);
        }
    }
}

i64 decodeInt(const map<string, string> &params, const string &key,
              i64 fallback, bool required, i64 low, i64 high) {
    auto found = params.find(key);
    if (found == params.end()) {
        if (required) {
            throw ProtocolError(Status::BadArg);
        }
        return fallback;
    }
    const string &text = found->second;
    size_t pos = 0;
    if (pos < text.size() && (text[pos] == '+' || text[pos] == '-')) {
        ++pos;
    }
    if (pos == text.size()) {
        throw ProtocolError(Status::BadArg);
    }
    for (size_t index = pos; index < text.size(); ++index) {
        if (!asciiDigit(text[index])) {
            throw ProtocolError(Status::BadArg);
        }
    }
    i64 value = 0;
    try {
        value = stoll(text);
    } catch (const out_of_range &) {
        throw ProtocolError(Status::Range);
    }
    if (value < low || value > high) {
        throw ProtocolError(Status::Range);
    }
    return value;
}

string decodeId(const map<string, string> &params, const string &key) {
    auto found = params.find(key);
    if (found == params.end()) {
        throw ProtocolError(Status::BadArg);
    }
    const string &value = found->second;
    if (value.empty()) {
        throw ProtocolError(Status::BadArg);
    }
    for (char ch : value) {
        if (!idChar(ch)) {
            throw ProtocolError(Status::BadArg);
        }
    }
    return value;
}

string decodeName(const map<string, string> &params) {
    return decodeId(params, "name");
}

}  // namespace engine
