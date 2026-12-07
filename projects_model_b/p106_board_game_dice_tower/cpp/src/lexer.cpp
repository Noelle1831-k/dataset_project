#include "common.hpp"
using namespace std;
using namespace engine;

string engine::lex_status_name(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Range: return "RANGE";
        case Status::State: return "STATE";
        case Status::Unknown: return "UNKNOWN";
        case Status::Syntax: return "SYNTAX";
    }
    return "STATE";
}

i64 engine::lex_decode_int(const string &text, i64 low, i64 high) {
    if (text.empty()) {
        throw ParseFailure(Status::BadArg);
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start == text.size()) {
        throw ParseFailure(Status::BadArg);
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            throw ParseFailure(Status::BadArg);
        }
    }
    i64 value = 0;
    try {
        value = stoll(text);
    } catch (...) {
        throw ParseFailure(Status::BadArg);
    }
    if (value < low || value > high) {
        throw ParseFailure(Status::Range);
    }
    return value;
}

string engine::lex_decode_name(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        throw ParseFailure(Status::BadArg);
    }
    for (char ch : text) {
        if (ch < 'a' || ch > 'z') {
            throw ParseFailure(Status::BadArg);
        }
    }
    return text;
}

ParsedLine engine::lex_parse_line(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    ParsedLine parsed;
    if (tokens.empty()) {
        return parsed;
    }
    string upper = tokens[0];
    transform(upper.begin(), upper.end(), upper.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    if (upper != tokens[0]) {
        throw ParseFailure(Status::Syntax);
    }
    parsed.command = tokens[0];
    for (size_t index = 1; index < tokens.size(); ++index) {
        size_t at = tokens[index].find('=');
        if (at == string::npos) {
            throw ParseFailure(Status::Syntax);
        }
        string key = tokens[index].substr(0, at);
        string value = tokens[index].substr(at + 1);
        if (key.empty() || value.empty() || parsed.fields.get(key) != nullptr) {
            throw ParseFailure(Status::BadArg);
        }
        for (char ch : key) {
            if (!(ch >= 'a' && ch <= 'z') && !(ch >= '0' && ch <= '9') && ch != '_') {
                throw ParseFailure(Status::BadArg);
            }
        }
        parsed.fields.items.emplace_back(key, value);
    }
    return parsed;
}
