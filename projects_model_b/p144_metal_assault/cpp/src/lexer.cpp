#include "common.hpp"

namespace engine {
using namespace std;

vector<string> splitTokens(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Status parseI64(const string &token, i64 low, i64 high, i64 &value) {
    if (token.empty()) {
        return Status::BadInt;
    }
    size_t pos = 0;
    bool negative = false;
    if (token[pos] == '+' || token[pos] == '-') {
        negative = token[pos] == '-';
        ++pos;
    }
    if (pos == token.size()) {
        return Status::BadInt;
    }
    i64 parsed = 0;
    for (; pos < token.size(); ++pos) {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return Status::BadInt;
        }
        int digit = ch - '0';
        if (parsed > (922337203685477580LL - digit) / 10) {
            return Status::Range;
        }
        parsed = parsed * 10 + digit;
    }
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return Status::Range;
    }
    value = parsed;
    return Status::Ok;
}

bool validId(const string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (char ch : token) {
        bool okay = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                    (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!okay) {
            return false;
        }
    }
    return true;
}

bool roleValue(const string &text, string &role) {
    string upper;
    for (char ch : text) {
        upper.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    if (upper == "ASSAULT" || upper == "RECON" || upper == "SUPPORT") {
        role = upper;
        return true;
    }
    return false;
}

Status parseOptions(const vector<string> &tokens,
                    const vector<string> &allowed,
                    map<string, string> &fields) {
    for (const string &token : tokens) {
        size_t split = token.find('=');
        if (split == string::npos) {
            return Status::Syntax;
        }
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        bool known = false;
        for (const string &entry : allowed) {
            known = known || entry == key;
        }
        if (key.empty() || value.empty() || !known || fields.count(key) != 0) {
            return Status::BadField;
        }
        fields[key] = value;
    }
    return Status::Ok;
}

string statusCode(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::BadInt: return "BAD_INT";
        case Status::Range: return "RANGE";
        case Status::BadId: return "BAD_ID";
        case Status::BadRole: return "BAD_ROLE";
        case Status::Duplicate: return "DUP_ID";
        case Status::Full: return "FULL";
        case Status::NotFound: return "NOT_FOUND";
        case Status::SameId: return "SAME_ID";
        case Status::Kia: return "KIA";
        case Status::TargetDown: return "TARGET_DOWN";
        case Status::Unknown: return "UNKNOWN_CMD";
        case Status::BadField: return "BAD_FIELD";
        case Status::BadValue: return "BAD_VALUE";
        default: return "EMPTY";
    }
}
}  // namespace engine
