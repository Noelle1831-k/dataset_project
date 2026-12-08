#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool valid_command(const string& word) {
    if (word.empty() || !isalpha(static_cast<unsigned char>(word[0]))) {
        return false;
    }
    for (size_t index = 1; index < word.size(); ++index) {
        char ch = word[index];
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_key(const string& word) {
    if (word.empty() || !islower(static_cast<unsigned char>(word[0]))) {
        return false;
    }
    for (char ch : word) {
        if (!islower(static_cast<unsigned char>(ch)) &&
            !isdigit(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_value(const string& word) {
    if (word.empty()) {
        return false;
    }
    for (char ch : word) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '.' &&
            ch != ':' && ch != '+' && ch != '-') {
            return false;
        }
    }
    return true;
}

}  // namespace

namespace engine {

string status_text(Status code) {
    switch (code) {
        case Status::Ok: return "OK";
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Duplicate: return "DUPLICATE";
        case Status::Range: return "RANGE";
        case Status::Unknown: return "UNKNOWN";
        case Status::Syntax: return "SYNTAX";
    }
    return "ARG";
}

void tokenize(const string& line, string& name, Params& params) {
    istringstream stream(line);
    vector<string> words;
    string word;
    while (stream >> word) {
        words.push_back(word);
    }
    if (words.empty()) {
        throw ProtocolError(Status::Empty);
    }
    if (!valid_command(words[0])) {
        throw ProtocolError(Status::Syntax);
    }
    name = words[0];
    for (char& ch : name) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    params.clear();
    for (size_t index = 1; index < words.size(); ++index) {
        const string& token = words[index];
        size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 >= token.size() ||
            token.find('=', equals + 1) != string::npos) {
            throw ProtocolError(Status::Syntax);
        }
        string key = token.substr(0, equals);
        string raw = token.substr(equals + 1);
        if (!valid_key(key) || !valid_value(raw)) {
            throw ProtocolError(Status::Syntax);
        }
        if (params.count(key) != 0) {
            throw ProtocolError(Status::Syntax);
        }
        params.emplace(key, raw);
    }
}

i64 parse_int(const string& raw, i64 low, i64 high) {
    size_t index = 0;
    bool negative = false;
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        index = 1;
    }
    if (index >= raw.size()) {
        throw ProtocolError(Status::BadArg);
    }
    i64 value = 0;
    for (; index < raw.size(); ++index) {
        char ch = raw[index];
        if (!isdigit(static_cast<unsigned char>(ch))) {
            throw ProtocolError(Status::BadArg);
        }
        int digit = ch - '0';
        if (value > (LLONG_MAX - digit) / 10) {
            throw ProtocolError(Status::Range);
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw ProtocolError(Status::Range);
    }
    return value;
}

string parse_id(const string& raw) {
    if (raw.empty() || raw.size() > 16) {
        throw ProtocolError(Status::BadArg);
    }
    for (char ch : raw) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            throw ProtocolError(Status::BadArg);
        }
    }
    return raw;
}

string parse_choice(const string& raw, const vector<string>& choices) {
    string value = raw;
    for (char& ch : value) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (find(choices.begin(), choices.end(), value) == choices.end()) {
        throw ProtocolError(Status::BadArg);
    }
    return value;
}

void require_params(const Params& params, const vector<string>& keys) {
    for (const string& key : keys) {
        if (params.count(key) == 0) {
            throw ProtocolError(Status::BadArg);
        }
    }
}

void reject_extra(const Params& params, const vector<string>& allowed) {
    for (const auto& entry : params) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw ProtocolError(Status::BadArg);
        }
    }
}

}  // namespace engine
