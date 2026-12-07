#include "common.hpp"

using namespace std;
using namespace engine;

const char *engine::codeName(Code code) {
    switch (code) {
        case Code::Ok: return "OK";
        case Code::Syntax: return "SYNTAX";
        case Code::BadArg: return "BAD_ARG";
        case Code::DupId: return "DUP_ID";
        case Code::NotFound: return "NOT_FOUND";
        case Code::Capacity: return "CAPACITY";
        case Code::NoHistory: return "NO_HISTORY";
        case Code::Empty: return "EMPTY";
        case Code::UnknownCmd: return "UNKNOWN_CMD";
        case Code::Internal: return "INTERNAL";
    }
    return "INTERNAL";
}

static bool isSpace(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

static bool isNameChar(char ch) {
    if (ch >= 'A' && ch <= 'Z') return true;
    if (ch >= 'a' && ch <= 'z') return true;
    if (ch >= '0' && ch <= '9') return true;
    return ch == '_' || ch == '-';
}

static bool isKeyChar(char ch) {
    return (ch >= 'a' && ch <= 'z') || ch == '_';
}

bool engine::tokenizeLine(const string &line, vector<string> &out) {
    out.clear();
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && isSpace(line[begin])) begin += 1;
    while (end > begin && isSpace(line[end - 1])) end -= 1;
    if (begin >= end) return false;
    string current;
    for (size_t index = begin; index < end; ++index) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t') {
            if (!current.empty()) {
                out.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) out.push_back(current);
    return !out.empty();
}

Pairs engine::parsePairs(const vector<string> &tokens) {
    Pairs pairs;
    for (const string &token : tokens) {
        size_t head = token.find('=');
        if (head == string::npos || head == 0) throw ProtocolError{Code::Syntax};
        if (token.find('=', head + 1) != string::npos) throw ProtocolError{Code::Syntax};
        string key = token.substr(0, head);
        string raw = token.substr(head + 1);
        if (key.size() > static_cast<size_t>(kMaxKeyLen) || !isKeyChar(key[0])) {
            throw ProtocolError{Code::Syntax};
        }
        for (char ch : key) {
            if (!isKeyChar(ch)) throw ProtocolError{Code::Syntax};
        }
        if (raw.empty() || raw.size() > static_cast<size_t>(kMaxValueLen)) {
            throw ProtocolError{Code::Syntax};
        }
        for (char ch : raw) {
            if (!isNameChar(ch)) throw ProtocolError{Code::Syntax};
        }
        if (pairs.has(key)) throw ProtocolError{Code::BadArg};
        pairs.data[key] = raw;
    }
    return pairs;
}

i64 engine::decodeInt(const string &raw, i64 low, i64 high) {
    size_t pos = 0;
    bool negative = false;
    if (!raw.empty() && (raw[0] == '+' || raw[0] == '-')) {
        negative = raw[0] == '-';
        pos = 1;
    }
    if (pos >= raw.size()) throw ProtocolError{Code::BadArg};
    if (raw.size() - pos > static_cast<size_t>(kMaxIntDigits)) {
        throw ProtocolError{Code::BadArg};
    }
    i64 value = 0;
    for (; pos < raw.size(); ++pos) {
        char ch = raw[pos];
        if (ch < '0' || ch > '9') throw ProtocolError{Code::BadArg};
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    if (negative) value = -value;
    if (value < low || value > high) throw ProtocolError{Code::BadArg};
    return value;
}

string engine::decodeId(const string &raw) {
    if (raw.empty() || raw.size() > static_cast<size_t>(kMaxValueLen)) {
        throw ProtocolError{Code::BadArg};
    }
    for (char ch : raw) {
        if (!isNameChar(ch)) throw ProtocolError{Code::BadArg};
    }
    return raw;
}

string engine::decodeEnum(const string &raw, const vector<string> &allowed) {
    for (const string &candidate : allowed) {
        if (candidate == raw) return raw;
    }
    throw ProtocolError{Code::BadArg};
}

void Pairs::require(const vector<string> &keys) const {
    for (const string &key : keys) {
        if (!has(key)) throw ProtocolError{Code::Syntax};
    }
}

void Pairs::rejectOthers(const vector<string> &allowed) const {
    for (const auto &entry : data) {
        bool known = false;
        for (const string &key : allowed) {
            if (entry.first == key) known = true;
        }
        if (!known) throw ProtocolError{Code::BadArg};
    }
}
