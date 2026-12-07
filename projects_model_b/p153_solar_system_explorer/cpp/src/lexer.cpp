#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool validCommand(const string &text) {
    if (text.empty() || text[0] < 'A' || text[0] > 'Z') {
        return false;
    }
    for (char ch : text) {
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool validKey(const string &text) {
    if (text.empty() || text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    for (char ch : text) {
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

}  // namespace

Status engine::parseLine(const string &raw, string &command, Args &args) {
    command.clear();
    args.clear();
    string line = raw;
    const auto first = line.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return Status::Ok;
    }
    const auto last = line.find_last_not_of(" \t\r\n");
    line = line.substr(first, last - first + 1);
    if (line.size() > kMaxLine) {
        return Status::BadArg;
    }
    istringstream stream(line);
    string token;
    if (!(stream >> command) || !validCommand(command)) {
        return Status::Syntax;
    }
    while (stream >> token) {
        const auto equal = token.find('=');
        if (equal == string::npos || equal == 0 || equal + 1 >= token.size()) {
            return Status::Syntax;
        }
        const string key = token.substr(0, equal);
        const string value = token.substr(equal + 1);
        if (!validKey(key)) {
            return Status::Syntax;
        }
        if (args.count(key) != 0) {
            return Status::Duplicate;
        }
        if (args.size() >= kMaxArgs) {
            return Status::BadArg;
        }
        args[key] = value;
    }
    return Status::Ok;
}

Status engine::parseInteger(const string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) {
        return Status::BadArg;
    }
    i64 value = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return Status::BadArg;
        }
        const int digit = ch - '0';
        if (value > (high - digit) / 10) {
            return Status::BadArg;
        }
        value = value * 10 + digit;
    }
    if (value < low || value > high) {
        return Status::BadArg;
    }
    out = value;
    return Status::Ok;
}

Status engine::requireArg(const Args &args, const string &key, string &out) {
    const auto found = args.find(key);
    if (found == args.end()) {
        return Status::BadArg;
    }
    out = found->second;
    return Status::Ok;
}

Status engine::rejectUnknown(const Args &args, initializer_list<string_view> allowed) {
    for (const auto &entry : args) {
        bool known = false;
        for (const auto candidate : allowed) {
            if (entry.first == candidate) {
                known = true;
                break;
            }
        }
        if (!known) {
            return Status::BadArg;
        }
    }
    return Status::Ok;
}
