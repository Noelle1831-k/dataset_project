#include "common.hpp"
using namespace std;
using namespace engine;

string engine::status_text(Status status) {
    switch (status) {
        case Status::BadArg: return "BAD_ARG";
        case Status::Syntax: return "SYNTAX";
        case Status::Unknown: return "UNKNOWN_CMD";
        case Status::Duplicate: return "DUPLICATE";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        default: return "OK";
    }
}

Tokens Lexer::tokenize(const std::string& line) {
    istringstream stream(line);
    Tokens tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

i64 Lexer::parse_int(const string& token, i64 low, i64 high) {
    size_t index = 0;
    i64 sign = 1;
    if (index < token.size() && (token[index] == '+' || token[index] == '-')) {
        if (token[index] == '-') sign = -1;
        ++index;
    }
    if (index == token.size()) throw ProtocolError(Status::BadArg);
    i64 value = 0;
    for (; index < token.size(); ++index) {
        char ch = token[index];
        if (ch < '0' || ch > '9') throw ProtocolError(Status::BadArg);
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) throw ProtocolError(Status::BadArg);
    }
    value *= sign;
    if (value < low || value > high) throw ProtocolError(Status::BadArg);
    return value;
}

bool Lexer::valid_name(const string& token) {
    if (token.empty() || token.size() > 24 || !isalpha(static_cast<unsigned char>(token[0]))) return false;
    for (char ch : token) {
        unsigned char safe = static_cast<unsigned char>(ch);
        if (!isalnum(safe) && ch != '_' && ch != '-') return false;
    }
    return true;
}

Params Lexer::collect(const Tokens& tokens) {
    Params params;
    for (const string& token : tokens) {
        size_t equal = token.find('=');
        if (equal == string::npos || token.find('=', equal + 1) != string::npos) throw ProtocolError(Status::Syntax);
        string key = token.substr(0, equal);
        string value = token.substr(equal + 1);
        if (key.empty() || value.empty() || params.count(key) != 0) throw ProtocolError(Status::BadArg);
        params[key] = value;
    }
    return params;
}

pair<string, Tokens> Lexer::command(const string& line) {
    Tokens tokens = tokenize(line);
    if (tokens.empty()) throw ProtocolError(Status::Syntax);
    string name = tokens.front();
    for (char& ch : name) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    tokens.erase(tokens.begin());
    return {name, tokens};
}
