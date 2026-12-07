#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

const char* lex_status_text(Status status) {
    switch (status) {
        case Status::Syntax: return "ERR SYNTAX";
        case Status::BadArg: return "ERR BAD_ARG";
        case Status::NotFound: return "ERR NOT_FOUND";
        case Status::Exists: return "ERR EXISTS";
        case Status::Cycle: return "ERR CYCLE";
        case Status::Capacity: return "ERR CAPACITY";
        case Status::Unknown: return "ERR UNKNOWN_CMD";
        case Status::Ok: break;
    }
    return "OK";
}

vector<string> lex_split(const string& line) {
    vector<string> parts;
    istringstream reader(line);
    string token;
    while (reader >> token) {
        parts.push_back(token);
    }
    return parts;
}

bool lex_valid_id(const string& text) {
    if (text.empty() || static_cast<int>(text.size()) > kMaxIdLen) {
        return false;
    }
    for (char ch : text) {
        const bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-' && ch != '.' && ch != '/') {
            return false;
        }
    }
    return true;
}

bool lex_decode_int(const string& text, i64 maximum, i64& out) {
    if (text.empty()) {
        return false;
    }
    i64 value = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        const i64 digit = ch - '0';
        if (value > (maximum - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    out = value;
    return true;
}

LineScan lex_scan_line(const string& line) {
    LineScan scan;
    const vector<string> parts = lex_split(line);
    if (parts.empty()) {
        return scan;
    }
    scan.command = parts[0];
    for (std::size_t i = 1; i < parts.size(); ++i) {
        const string& token = parts[i];
        const std::size_t pos = token.find('=');
        if (pos == string::npos || token.find('=', pos + 1) != string::npos || pos == 0) {
            scan.status = Status::Syntax;
            return scan;
        }
        const string key = token.substr(0, pos);
        for (char ch : key) {
            if (!(ch >= 'a' && ch <= 'z') && ch != '_') {
                scan.status = Status::Syntax;
                return scan;
            }
        }
        if (scan.args.count(key) != 0) {
            scan.status = Status::Syntax;
            return scan;
        }
        scan.args[key] = token.substr(pos + 1);
    }
    return scan;
}

Status lex_require_keys(const map<string, string>& args,
                        const vector<string>& required,
                        const vector<string>& optional) {
    for (const auto& entry : args) {
        bool allowed = false;
        for (const string& key : required) {
            if (key == entry.first) {
                allowed = true;
            }
        }
        for (const string& key : optional) {
            if (key == entry.first) {
                allowed = true;
            }
        }
        if (!allowed) {
            return Status::Syntax;
        }
    }
    for (const string& key : required) {
        if (args.count(key) == 0) {
            return Status::Syntax;
        }
    }
    return Status::Ok;
}

}  // namespace engine
