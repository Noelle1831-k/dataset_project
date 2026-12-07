#include "common.hpp"

using namespace std;

namespace engine {

vector<string> tokenize(const string& line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

string decode_id(const string& token) {
    if (token.empty() || token.size() > 32) throw ProtocolError{Status::BadArg, "ARG"};
    for (char ch : token) {
        const bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!(alpha || digit || ch == '_' || ch == '-')) {
            throw ProtocolError{Status::BadArg, "ARG"};
        }
    }
    return token;
}

int decode_int(const string& token, int low, int high) {
    if (token.empty() || token[0] == '+') throw ProtocolError{Status::BadArg, "ARG"};
    const size_t start = token[0] == '-' ? 1 : 0;
    if (start == token.size()) throw ProtocolError{Status::BadArg, "ARG"};
    for (size_t index = start; index < token.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) {
            throw ProtocolError{Status::BadArg, "ARG"};
        }
    }
    i64 value = 0;
    try {
        value = stoll(token);
    } catch (const exception&) {
        throw ProtocolError{Status::BadArg, "ARG"};
    }
    if (value < low || value > high) throw ProtocolError{Status::BadArg, "ARG"};
    return static_cast<int>(value);
}

i64 decode_score(const string& token, i64 low, i64 high) {
    if (token.empty() || token[0] == '+') throw ProtocolError{Status::BadArg, "ARG"};
    const size_t start = token[0] == '-' ? 1 : 0;
    if (start == token.size()) throw ProtocolError{Status::BadArg, "ARG"};
    for (size_t index = start; index < token.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) {
            throw ProtocolError{Status::BadArg, "ARG"};
        }
    }
    i64 value = 0;
    try {
        value = stoll(token);
    } catch (const exception&) {
        throw ProtocolError{Status::BadArg, "ARG"};
    }
    if (value < low || value > high) throw ProtocolError{Status::BadArg, "ARG"};
    return value;
}

string decode_choice(const string& token, const vector<string>& names) {
    string lowered = token;
    for (char& ch : lowered) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (!contains_name(names, lowered)) throw ProtocolError{Status::BadArg, "ARG"};
    return lowered;
}

vector<pair<string, string>> split_pairs(const vector<string>& tokens) {
    vector<pair<string, string>> pairs;
    set<string> seen;
    for (const string& token : tokens) {
        const size_t at = token.find('=');
        if (at == string::npos) throw ProtocolError{Status::BadArg, "SYNTAX"};
        const string key = token.substr(0, at);
        const string value = token.substr(at + 1);
        const vector<string> fields = {"style", "width", "border", "effect"};
        if (!contains_name(fields, key) || value.empty() || seen.count(key) != 0) {
            throw ProtocolError{Status::BadArg, "SYNTAX"};
        }
        seen.insert(key);
        pairs.emplace_back(key, value);
    }
    if (pairs.empty()) throw ProtocolError{Status::BadArg, "SYNTAX"};
    return pairs;
}

FilterClauses decode_filter_clauses(const vector<string>& tokens) {
    FilterClauses clauses;
    set<string> seen;
    for (const string& token : tokens) {
        const size_t at = token.find('=');
        if (at == string::npos) throw ProtocolError{Status::BadArg, "SYNTAX"};
        const string key = token.substr(0, at);
        const string value = token.substr(at + 1);
        if (value.empty() || seen.count(key) != 0) {
            throw ProtocolError{Status::BadArg, "SYNTAX"};
        }
        seen.insert(key);
        if (key == "style") {
            clauses.style = decode_choice(value, STYLES);
            clauses.has_style = true;
        } else if (key == "effect") {
            clauses.effect = decode_choice(value, EFFECTS);
            clauses.has_effect = true;
        } else if (key == "sort") {
            clauses.sort_key = decode_choice(value, {"score", "width", "border", "id"});
        } else if (key == "min_width") {
            clauses.min_width = decode_int(value, 0, 2000);
            clauses.has_min_width = true;
        } else if (key == "max_width") {
            clauses.max_width = decode_int(value, 0, 2000);
            clauses.has_max_width = true;
        } else if (key == "min_score") {
            clauses.min_score = decode_score(value, 0, 100000);
            clauses.has_min_score = true;
        } else if (key == "max_score") {
            clauses.max_score = decode_score(value, 0, 100000);
            clauses.has_max_score = true;
        } else if (key == "limit") {
            clauses.limit = decode_int(value, 1, 1000);
            clauses.has_limit = true;
        } else {
            throw ProtocolError{Status::BadArg, "ARG"};
        }
    }
    return clauses;
}

}  // namespace engine
