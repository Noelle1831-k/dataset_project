#include "common.hpp"

using namespace std;
using namespace engine;

string engine::trimCopy(const string &value) {
    size_t first = 0;
    while (first < value.size() && isspace(static_cast<unsigned char>(value[first])) != 0) {
        first += 1;
    }
    size_t last = value.size();
    while (last > first && isspace(static_cast<unsigned char>(value[last - 1])) != 0) {
        last -= 1;
    }
    return value.substr(first, last - first);
}

string engine::lowerAscii(const string &value) {
    string lowered = value;
    for (char &ch : lowered) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return lowered;
}

Lexed engine::splitCommand(const string &line) {
    Lexed out;
    const string trimmed = trimCopy(line);
    if (trimmed.empty()) {
        out.error = "EMPTY";
        return out;
    }
    istringstream stream(trimmed);
    string item;
    stream >> out.cmd;
    for (char &ch : out.cmd) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    while (stream >> item) {
        const size_t equals = item.find('=');
        if (equals == string::npos || item.find('=', equals + 1) != string::npos) {
            out.error = "SYNTAX";
            return out;
        }
        const string key = lowerAscii(item.substr(0, equals));
        const string value = item.substr(equals + 1);
        if (key.empty() || value.empty() || out.args.count(key) > 0) {
            out.error = "SYNTAX";
            return out;
        }
        out.args[key] = value;
    }
    return out;
}

Decoded engine::decodeInt(const string &raw, i64 low, i64 high) {
    Decoded out;
    if (raw.empty()) {
        out.error = "BAD_ARG";
        return out;
    }
    size_t index = 0;
    bool negative = false;
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        index = 1;
    }
    if (index >= raw.size()) {
        out.error = "BAD_ARG";
        return out;
    }
    i64 value = 0;
    bool overflow = false;
    for (; index < raw.size(); index += 1) {
        if (isdigit(static_cast<unsigned char>(raw[index])) == 0) {
            out.error = "BAD_ARG";
            return out;
        }
        const int digit = raw[index] - '0';
        if (value > 1000000000000LL / 10) {
            overflow = true;
        } else {
            value = value * 10 + digit;
        }
    }
    if (overflow) {
        out.error = "BAD_ARG";
        return out;
    }
    out.value = negative ? -value : value;
    if (out.value < low || out.value > high) {
        out.error = "BAD_ARG";
    }
    return out;
}

Decoded engine::decodeToken(const string &raw, size_t maxLen) {
    Decoded out;
    if (raw.empty() || raw.size() > maxLen) {
        out.error = "BAD_ARG";
        return out;
    }
    for (char ch : raw) {
        const bool alpha = isalnum(static_cast<unsigned char>(ch)) != 0;
        if (!alpha && ch != '_' && ch != '-') {
            out.error = "BAD_ARG";
            return out;
        }
    }
    out.text = raw;
    for (char &ch : out.text) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return out;
}

Decoded engine::decodeRole(const string &raw) {
    Decoded out;
    const string role = lowerAscii(raw);
    if (role == "tank" || role == "healer" || role == "dps" || role == "support") {
        out.text = role;
    } else {
        out.error = "BAD_ARG";
    }
    return out;
}

string engine::exactKeys(const map<string, string> &args,
                         const vector<string> &required) {
    if (args.size() != required.size()) {
        return "SYNTAX";
    }
    for (const string &key : required) {
        if (args.count(key) == 0) {
            return "SYNTAX";
        }
    }
    return "";
}

string engine::optionalKeys(const map<string, string> &args,
                            const vector<string> &required,
                            const vector<string> &optional) {
    for (const string &key : required) {
        if (args.count(key) == 0) {
            return "SYNTAX";
        }
    }
    for (const auto &pair : args) {
        bool allowed = false;
        for (const string &key : required) {
            if (pair.first == key) {
                allowed = true;
            }
        }
        for (const string &key : optional) {
            if (pair.first == key) {
                allowed = true;
            }
        }
        if (!allowed) {
            return "SYNTAX";
        }
    }
    return "";
}
