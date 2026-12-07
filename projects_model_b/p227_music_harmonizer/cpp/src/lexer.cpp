#include "common.hpp"

using namespace std;
using namespace engine;

Parsed engine::parse_line(const string &line) {
    Parsed parsed;
    istringstream input(line);
    string command;
    if (!(input >> command)) {
        return parsed;
    }
    for (char &ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    parsed.command = command;
    bool alpha = !command.empty();
    for (char ch : command) {
        if (!(ch >= 'A' && ch <= 'Z')) {
            alpha = false;
        }
    }
    if (!alpha) {
        parsed.error = "SYNTAX";
        return parsed;
    }
    string field;
    while (input >> field) {
        const size_t at = field.find('=');
        if (at == string::npos || at == 0 || at + 1 == field.size()) {
            parsed.error = "SYNTAX";
            parsed.args.clear();
            return parsed;
        }
        const string key = field.substr(0, at);
        if (parsed.args.find(key) != parsed.args.end()) {
            parsed.error = "SYNTAX";
            parsed.args.clear();
            return parsed;
        }
        parsed.args[key] = field.substr(at + 1);
    }
    return parsed;
}

Status engine::parse_uint(const string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) {
        return Status::BadArg;
    }
    i64 value = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return Status::BadArg;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            return Status::BadArg;
        }
    }
    if (value < low) {
        return Status::BadArg;
    }
    out = value;
    return Status::Ok;
}

Status engine::parse_id(const string &text, string &out) {
    if (text.empty() || text.size() > 24) {
        return Status::BadArg;
    }
    for (char ch : text) {
        const bool valid = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                           (ch >= '0' && ch <= '9') || ch == '_';
        if (!valid) {
            return Status::BadArg;
        }
    }
    out = text;
    return Status::Ok;
}

Status engine::parse_notes(const string &text, vector<i64> &out) {
    vector<i64> notes;
    istringstream input(text);
    string part;
    while (getline(input, part, ',')) {
        i64 note = 0;
        if (notes.size() >= static_cast<size_t>(kMaxNotes) ||
            parse_uint(part, 0, 127, note) != Status::Ok) {
            return Status::BadArg;
        }
        notes.push_back(note);
    }
    if (notes.empty()) {
        return Status::BadArg;
    }
    out = notes;
    return Status::Ok;
}

string engine::check_args(const map<string, string> &args,
                          initializer_list<string> allowed) {
    for (const auto &entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            return "SYNTAX";
        }
    }
    return "";
}
