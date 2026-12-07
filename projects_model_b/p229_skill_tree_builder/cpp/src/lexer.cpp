#include "common.hpp"

using namespace std;

namespace engine {

vector<string> lex_split(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Status lex_parse_int(const string &token, i64 low, i64 high, i64 &value) {
    if (token.empty()) {
        return Status::Range;
    }
    bool negative = token[0] == '-';
    string body = negative ? token.substr(1) : token;
    if (body.empty()) {
        return Status::Range;
    }
    i64 total = 0;
    for (char ch : body) {
        if (ch < '0' || ch > '9') {
            return Status::Range;
        }
        total = total * 10 + (ch - '0');
        if (total > high + 1) {
            return Status::Range;
        }
    }
    if (negative) {
        if (body == "0" || total == 0) {
            return Status::Range;
        }
        total = -total;
    }
    if (total < low || total > high) {
        return Status::Range;
    }
    value = total;
    return Status::Ok;
}

Status lex_parse_id(const string &token, string &value) {
    if (token.empty() || token.size() > 31) {
        return Status::Syntax;
    }
    for (char ch : token) {
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                  (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return Status::Syntax;
        }
    }
    value = token;
    return Status::Ok;
}

Status lex_parse_state(const string &token, string &value) {
    if (token == "learned" || token == "maxed" || token == "locked" ||
        token == "available" || token == "all") {
        value = token;
        return Status::Ok;
    }
    return Status::Syntax;
}

bool lex_decode_pair(const string &token, const string &key, string &value) {
    string prefix = key + "=";
    if (token.size() < prefix.size() ||
        token.compare(0, prefix.size(), prefix) != 0) {
        return false;
    }
    value = token.substr(prefix.size());
    return true;
}

string status_text(Status status) {
    switch (status) {
        case Status::Syntax: return "E_SYNTAX";
        case Status::Range: return "E_RANGE";
        case Status::State: return "E_STATE";
        case Status::Duplicate: return "E_DUP";
        case Status::NotFound: return "E_NOT_FOUND";
        case Status::Prereq: return "E_PREREQ";
        case Status::Budget: return "E_BUDGET";
        case Status::Rank: return "E_RANK";
        case Status::Dependent: return "E_DEPENDENT";
        case Status::Rollback: return "E_ROLLBACK";
        case Status::Command: return "E_COMMAND";
        case Status::Ok: return "OK";
    }
    return "E_SYNTAX";
}

}  // namespace engine
