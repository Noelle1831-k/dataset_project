#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

Lines engine::splitTokens(const string &line) {
    Lines tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Pairs engine::parsePairs(const Lines &tokens) {
    Pairs pairs;
    for (const string &token : tokens) {
        size_t equals = token.find('=');
        if (equals == string::npos || token.find('=', equals + 1) != string::npos) {
            throw LexError("SYNTAX");
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        if (key.empty() || value.empty()) {
            throw LexError("SYNTAX");
        }
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (pairs.count(key) > 0) {
            throw LexError("BAD_ARG");
        }
        pairs[key] = value;
    }
    return pairs;
}

void engine::requireKeys(const Pairs &pairs, const Lines &required, const Lines &optional) {
    for (const auto &entry : pairs) {
        bool allowed = find(required.begin(), required.end(), entry.first) != required.end() ||
                       find(optional.begin(), optional.end(), entry.first) != optional.end();
        if (!allowed) {
            throw LexError("BAD_ARG");
        }
    }
    for (const string &key : required) {
        if (pairs.count(key) == 0) {
            throw LexError("SYNTAX");
        }
    }
}

i64 engine::parseDecimal(const string &value, i64 low, i64 high) {
    if (value.empty()) {
        throw LexError("BAD_ARG");
    }
    for (char ch : value) {
        if (ch < '0' || ch > '9') {
            throw LexError("BAD_ARG");
        }
    }
    i64 number = 0;
    try {
        number = stoll(value);
    } catch (const exception &) {
        throw LexError("BAD_ARG");
    }
    if (number < low || number > high) {
        throw LexError("BAD_ARG");
    }
    return number;
}

string engine::validateId(const string &value) {
    if (value.empty() || value.size() > 16) {
        throw LexError("BAD_ARG");
    }
    for (char ch : value) {
        bool ok = isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-';
        if (!ok) {
            throw LexError("BAD_ARG");
        }
    }
    return value;
}

string engine::validateIp(const string &value) {
    vector<string> parts;
    size_t start = 0;
    while (true) {
        size_t dot = value.find('.', start);
        parts.push_back(value.substr(start, dot - start));
        if (dot == string::npos) {
            break;
        }
        start = dot + 1;
    }
    if (parts.size() != 4) {
        throw LexError("BAD_ARG");
    }
    for (const string &part : parts) {
        if (part.empty() || part.size() > 3) {
            throw LexError("BAD_ARG");
        }
        for (char ch : part) {
            if (ch < '0' || ch > '9') {
                throw LexError("BAD_ARG");
            }
        }
        if (stoi(part) > 255) {
            throw LexError("BAD_ARG");
        }
    }
    return value;
}

string engine::validateProto(const string &value) {
    string proto = value;
    for (char &ch : proto) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (proto != "icmp" && proto != "tcp" && proto != "udp") {
        throw LexError("BAD_ARG");
    }
    return proto;
}

i64 engine::validatePort(const string &value) { return parseDecimal(value, 1, 65535); }

i64 engine::validateBytes(const string &value) { return parseDecimal(value, 0, 1000000000); }
