#include "common.hpp"
using namespace std;
using namespace engine;

string engine::status_code(Status status) {
    switch (status) {
        case Status::BadSyntax: return "BAD_SYNTAX";
        case Status::BadInt: return "BAD_INT";
        case Status::BadName: return "BAD_NAME";
        case Status::Duplicate: return "DUPLICATE";
        case Status::NotFound: return "NOT_FOUND";
        case Status::NoHistory: return "NO_HISTORY";
        case Status::UnknownCommand: return "UNKNOWN_COMMAND";
        default: return "BAD_SYNTAX";
    }
}

Status engine::lex_tokenize(const string& line, vector<string>& tokens) {
    tokens.clear();
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() &&
               isspace(static_cast<unsigned char>(line[index])) != 0) {
            ++index;
        }
        const size_t start = index;
        while (index < line.size() &&
               isspace(static_cast<unsigned char>(line[index])) == 0) {
            ++index;
        }
        if (index > start) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return Status::Ok;
}

Status engine::lex_name(const string& text, string& value) {
    if (text.empty() || text.size() > 24) {
        return Status::BadName;
    }
    for (char ch : text) {
        if (isalnum(static_cast<unsigned char>(ch)) == 0 &&
            ch != '_' && ch != '.' && ch != ':' && ch != '-') {
            return Status::BadName;
        }
    }
    value = text;
    return Status::Ok;
}
#include "common.hpp"
using namespace std;
using namespace engine;

Status engine::lex_int(const string& text, i64 minimum, i64 maximum, i64& value) {
    if (text.empty()) {
        return Status::BadInt;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (index == text.size()) {
        return Status::BadInt;
    }
    i64 magnitude = 0;
    for (; index < text.size(); ++index) {
        const char ch = text[index];
        if (ch < '0' || ch > '9') {
            return Status::BadInt;
        }
        const i64 digit = ch - '0';
        if (magnitude > (maximum - digit) / 10) {
            return Status::BadInt;
        }
        magnitude = magnitude * 10 + digit;
    }
    value = negative ? -magnitude : magnitude;
    return (value < minimum || value > maximum) ? Status::BadInt : Status::Ok;
}

Status engine::lex_quantity(const string& text, i64& value) {
    return lex_int(text, -MAX_QUANTITY, MAX_QUANTITY, value);
}

Status engine::lex_pairs(const vector<string>& tokens,
                         const set<string>& allowed,
                         map<string, string>& pairs) {
    pairs.clear();
    for (const string& token : tokens) {
        const size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 == token.size() ||
            token.find('=', equals + 1) != string::npos) {
            return Status::BadSyntax;
        }
        const string key = token.substr(0, equals);
        if (allowed.count(key) == 0 || pairs.count(key) != 0) {
            return Status::BadSyntax;
        }
        pairs[key] = token.substr(equals + 1);
    }
    return Status::Ok;
}

Status engine::lex_required(const map<string, string>& pairs,
                            const vector<string>& required,
                            const vector<string>& optional) {
    set<string> accepted(optional.begin(), optional.end());
    for (const string& key : required) {
        if (pairs.count(key) == 0) {
            return Status::BadSyntax;
        }
        accepted.insert(key);
    }
    for (const auto& item : pairs) {
        if (accepted.count(item.first) == 0) {
            return Status::BadSyntax;
        }
    }
    return Status::Ok;
}
