#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string trim(const string &text) {
    size_t first = 0;
    while (first < text.size() && isspace(static_cast<unsigned char>(text[first]))) {
        first += 1;
    }
    size_t last = text.size();
    while (last > first && isspace(static_cast<unsigned char>(text[last - 1]))) {
        last -= 1;
    }
    return text.substr(first, last - first);
}

bool compactWord(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (char ch : text) {
        unsigned char code = static_cast<unsigned char>(ch);
        if (!isalnum(code) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
}  // namespace

string engine::statusCode(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "ARG";
        case Status::Dup: return "DUP";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Command: return "COMMAND";
        default: return "OK";
    }
}

bool engine::hasField(const Fields &fields, const string &key) {
    return fields.find(key) != fields.end();
}

Lexed engine::lexLine(const string &line) {
    string text = trim(line);
    Lexed out;
    if (text.empty()) {
        return out;
    }
    vector<string> parts;
    size_t cursor = 0;
    while (cursor < text.size()) {
        while (cursor < text.size() && isspace(static_cast<unsigned char>(text[cursor]))) {
            cursor += 1;
        }
        size_t start = cursor;
        while (cursor < text.size() && !isspace(static_cast<unsigned char>(text[cursor]))) {
            cursor += 1;
        }
        if (start < cursor) {
            parts.push_back(text.substr(start, cursor - start));
        }
    }
    if (parts.size() > 7 || parts[0].size() > 12) {
        throw ProtocolError(Status::Syntax);
    }
    for (char ch : parts[0]) {
        if (!isalpha(static_cast<unsigned char>(ch))) {
            throw ProtocolError(Status::Syntax);
        }
    }
    out.empty = false;
    out.command = parts[0];
    for (size_t index = 0; index < out.command.size(); index += 1) {
        out.command[index] = static_cast<char>(toupper(static_cast<unsigned char>(out.command[index])));
    }
    for (size_t index = 1; index < parts.size(); index += 1) {
        const string &token = parts[index];
        size_t at = token.find('=');
        if (at == string::npos || at == 0 || at + 1 >= token.size()) {
            throw ProtocolError(Status::Syntax);
        }
        string key = token.substr(0, at);
        if (key.size() > 12) {
            throw ProtocolError(Status::Syntax);
        }
        for (char ch : key) {
            if (!islower(static_cast<unsigned char>(ch))) {
                throw ProtocolError(Status::Syntax);
            }
        }
        if (hasField(out.fields, key)) {
            throw ProtocolError(Status::Syntax);
        }
        out.fields[key] = token.substr(at + 1);
    }
    return out;
}

i64 engine::decodeInt(const Fields &fields, const string &key, i64 fallback) {
    auto found = fields.find(key);
    if (found == fields.end()) {
        return fallback;
    }
    const string &raw = found->second;
    size_t index = (raw[0] == '+' || raw[0] == '-') ? 1 : 0;
    if (index == raw.size()) {
        throw ProtocolError(Status::BadArg);
    }
    for (size_t pos = index; pos < raw.size(); pos += 1) {
        if (!isdigit(static_cast<unsigned char>(raw[pos]))) {
            throw ProtocolError(Status::BadArg);
        }
    }
    try {
        long long value = stoll(raw);
        if (value < -2147483648LL || value > 2147483647LL) {
            throw ProtocolError(Status::BadArg);
        }
        return static_cast<i64>(value);
    } catch (const ProtocolError &) {
        throw;
    } catch (const exception &) {
        throw ProtocolError(Status::BadArg);
    }
}

string engine::fieldToken(const Fields &fields, const string &key) {
    auto found = fields.find(key);
    if (found == fields.end() || !compactWord(found->second, 32)) {
        throw ProtocolError(Status::BadArg);
    }
    return found->second;
}

void engine::allowedKeys(const Fields &fields, initializer_list<string> names) {
    for (const auto &entry : fields) {
        bool known = false;
        for (const string &name : names) {
            if (entry.first == name) {
                known = true;
                break;
            }
        }
        if (!known) {
            throw ProtocolError(Status::Syntax);
        }
    }
}
