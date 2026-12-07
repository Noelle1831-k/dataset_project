#include "common.hpp"

using namespace std;
using namespace engine;

static bool asciiLetter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static bool asciiDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

static string upperText(const string &text) {
    string result = text;
    for (char &ch : result) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return result;
}

static string lowerText(const string &text) {
    string result = text;
    for (char &ch : result) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return result;
}

ParsedCommand engine::tokenize(const string &line) {
    ParsedCommand command;
    vector<string> parts;
    string token;
    size_t cursor = 0;
    while (cursor < line.size()) {
        while (cursor < line.size() && isspace(static_cast<unsigned char>(line[cursor]))) {
            cursor += 1;
        }
        size_t start = cursor;
        while (cursor < line.size() && !isspace(static_cast<unsigned char>(line[cursor]))) {
            cursor += 1;
        }
        if (start < cursor) {
            parts.push_back(line.substr(start, cursor - start));
        }
    }
    if (parts.empty()) {
        return command;
    }
    command.verb = upperText(parts[0]);
    for (size_t index = 1; index < parts.size(); index += 1) {
        const string &part = parts[index];
        size_t equal = part.find('=');
        if (equal == string::npos || part.find('=', equal + 1) != string::npos ||
            equal == 0 || equal + 1 == part.size()) {
            throw ProtocolError("SYNTAX");
        }
        string key = part.substr(0, equal);
        for (char ch : key) {
            if (!asciiLetter(ch)) {
                throw ProtocolError("KEY");
            }
        }
        key = lowerText(key);
        if (command.args.count(key) != 0) {
            throw ProtocolError("KEY");
        }
        command.args[key] = part.substr(equal + 1);
    }
    return command;
}

i64 engine::decodeInt(const string &text, i64 low, i64 high) {
    if (text.empty()) {
        throw ProtocolError("VALUE");
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size()) {
        throw ProtocolError("VALUE");
    }
    for (size_t index = start; index < text.size(); index += 1) {
        if (!asciiDigit(text[index])) {
            throw ProtocolError("VALUE");
        }
    }
    i64 value = stoll(text);
    if (value < low || value > high) {
        throw ProtocolError("VALUE");
    }
    return value;
}

string engine::decodeId(const string &text) {
    string ident = lowerText(text);
    if (ident.size() < 1 || ident.size() > 24) {
        throw ProtocolError("ID");
    }
    for (char ch : ident) {
        if (!(asciiLetter(ch) || asciiDigit(ch) || ch == '_' || ch == '-')) {
            throw ProtocolError("ID");
        }
    }
    return ident;
}

string engine::decodeName(const string &text) {
    if (text.size() < 1 || text.size() > 24) {
        throw ProtocolError("NAME");
    }
    for (char ch : text) {
        if (!(asciiLetter(ch) || asciiDigit(ch) || ch == '_' || ch == '-' || ch == '.')) {
            throw ProtocolError("NAME");
        }
    }
    return text;
}

string engine::decodeGroup(const string &text) {
    string group = upperText(text);
    if (group != "X" && group != "Y" && group != "Z") {
        throw ProtocolError("GROUP");
    }
    return group;
}

string engine::decodeMethod(const string &text) {
    string method = lowerText(text);
    if (method != "pearson" && method != "spearman") {
        throw ProtocolError("METHOD");
    }
    return method;
}

bool engine::hasArg(const ParsedCommand &command, const string &key) {
    return command.args.count(key) != 0;
}

string engine::requireArg(const ParsedCommand &command, const string &key) {
    auto found = command.args.find(key);
    if (found == command.args.end()) {
        throw ProtocolError("VALUE");
    }
    return found->second;
}

void engine::rejectUnknown(const ParsedCommand &command,
                           const vector<string> &allowed) {
    for (const auto &entry : command.args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw ProtocolError("ARG");
        }
    }
}

i64 engine::optionalInt(const ParsedCommand &command, const string &key,
                        i64 fallback, i64 low, i64 high) {
    if (!hasArg(command, key)) {
        return fallback;
    }
    return decodeInt(command.args.at(key), low, high);
}
