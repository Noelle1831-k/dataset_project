#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

string trim(const string &text) {
    size_t first = 0;
    while (first < text.size() && std::isspace(static_cast<unsigned char>(text[first]))) {
        first += 1;
    }
    size_t last = text.size();
    while (last > first && std::isspace(static_cast<unsigned char>(text[last - 1]))) {
        last -= 1;
    }
    return text.substr(first, last - first);
}

bool Command::has(const string &key) const {
    for (const auto &pair : args) {
        if (pair.first == key) {
            return true;
        }
    }
    return false;
}

string Command::value(const string &key) const {
    for (const auto &pair : args) {
        if (pair.first == key) {
            return pair.second;
        }
    }
    return "";
}

bool tokenize(const string &line, Command &out) {
    const string cleaned = trim(line);
    if (cleaned.empty()) {
        return false;
    }
    vector<string> parts;
    size_t cursor = 0;
    while (cursor < cleaned.size()) {
        while (cursor < cleaned.size() && std::isspace(static_cast<unsigned char>(cleaned[cursor]))) {
            cursor += 1;
        }
        const size_t start = cursor;
        while (cursor < cleaned.size() && !std::isspace(static_cast<unsigned char>(cleaned[cursor]))) {
            cursor += 1;
        }
        if (start < cursor) {
            parts.push_back(cleaned.substr(start, cursor - start));
        }
    }
    if (parts.empty()) {
        return false;
    }
    out.name = parts[0];
    for (char &ch : out.name) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t index = 1; index < parts.size(); index += 1) {
        const size_t at = parts[index].find('=');
        if (at == string::npos) {
            return false;
        }
        string key = parts[index].substr(0, at);
        const string val = parts[index].substr(at + 1);
        for (char &ch : key) {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }
        if (key.empty()) {
            return false;
        }
        for (const auto &pair : out.args) {
            if (pair.first == key) {
                return false;
            }
        }
        out.args.emplace_back(key, val);
    }
    return true;
}

bool parseI64(const string &text, i64 lo, i64 hi, i64 &out) {
    const string body = (!text.empty() && text[0] == '-') ? text.substr(1) : text;
    if (body.empty() || body.size() > 9) {
        return false;
    }
    for (char ch : body) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    i64 value = 0;
    for (char ch : body) {
        value = value * 10 + (ch - '0');
    }
    if (!text.empty() && text[0] == '-') {
        value = -value;
    }
    if (value < lo || value > hi) {
        return false;
    }
    out = value;
    return true;
}

Status argInt(const Command &cmd, const string &key, i64 lo, i64 hi, i64 &out) {
    if (!cmd.has(key)) {
        return Status::MissingArg;
    }
    return parseI64(cmd.value(key), lo, hi, out) ? Status::Ok : Status::BadArg;
}

Status argIntDefault(const Command &cmd, const string &key, i64 lo, i64 hi, i64 fallback, i64 &out) {
    if (!cmd.has(key)) {
        out = fallback;
        return Status::Ok;
    }
    return parseI64(cmd.value(key), lo, hi, out) ? Status::Ok : Status::BadArg;
}

Status argChoice(const Command &cmd, const string &key, const vector<string> &allowed, string &out) {
    if (!cmd.has(key)) {
        return Status::MissingArg;
    }
    out = cmd.value(key);
    for (char &ch : out) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    for (const auto &item : allowed) {
        if (item == out) {
            return Status::Ok;
        }
    }
    return Status::BadArg;
}

Status argChoiceDefault(const Command &cmd, const string &key, const vector<string> &allowed,
                        const string &fallback, string &out) {
    if (!cmd.has(key)) {
        out = fallback;
        return Status::Ok;
    }
    return argChoice(cmd, key, allowed, out);
}

Status argEdges(const Command &cmd, const string &key, Piece &piece) {
    if (!cmd.has(key)) {
        return Status::MissingArg;
    }
    const string raw = cmd.value(key);
    vector<string> fields;
    size_t start = 0;
    while (true) {
        const size_t at = raw.find(',', start);
        if (at == string::npos) {
            fields.push_back(raw.substr(start));
            break;
        }
        fields.push_back(raw.substr(start, at - start));
        start = at + 1;
    }
    if (fields.size() != 4) {
        return Status::BadArg;
    }
    for (size_t index = 0; index < fields.size(); index += 1) {
        i64 value = 0;
        if (!parseI64(fields[index], 0, 9, value)) {
            return Status::BadArg;
        }
        piece.edges[index] = static_cast<int>(value);
    }
    return Status::Ok;
}

bool strayKey(const Command &cmd, const vector<string> &allowed) {
    for (const auto &pair : cmd.args) {
        bool seen = false;
        for (const auto &key : allowed) {
            if (pair.first == key) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            return true;
        }
    }
    return false;
}

string errorToken(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::UnknownCmd: return "UNKNOWN_CMD";
        case Status::MissingArg: return "MISSING_ARG";
        case Status::BadArg: return "BAD_ARG";
        case Status::DuplicateId: return "DUPLICATE_ID";
        case Status::SlotTaken: return "SLOT_TAKEN";
        case Status::UnknownId: return "UNKNOWN_ID";
        case Status::AlreadyPlaced: return "ALREADY_PLACED";
        case Status::NotPlaced: return "NOT_PLACED";
        case Status::NoHistory: return "NO_HISTORY";
        case Status::ArgRange: return "ARG_RANGE";
        case Status::Ok: break;
    }
    return "BAD_ARG";
}

} // namespace engine
