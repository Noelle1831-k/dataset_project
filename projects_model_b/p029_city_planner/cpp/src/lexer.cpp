#include "common.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>

using namespace std;
using namespace engine;

namespace {
bool allowedField(const string &command, const string &key) {
    if (command == "INIT") return key == "budget";
    if (command == "BUILD") return key == "id" || key == "kind" || key == "district";
    if (command == "UPGRADE" || command == "DEMOLISH") return key == "id";
    if (command == "STEP" || command == "ROLLBACK") return key == "n";
    if (command == "QUERY") {
        return key == "mode" || key == "kind" || key == "district" ||
               key == "sort" || key == "order" || key == "limit";
    }
    return false;
}
}  // namespace

ParsedRequest engine::parseLine(const string &line) {
    ParsedRequest request;
    vector<string> parts;
    istringstream stream(line);
    string token;
    while (stream >> token) parts.push_back(token);
    if (parts.empty()) return request;
    request.present = true;
    request.command = parts[0];
    transform(request.command.begin(), request.command.end(),
              request.command.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    if (request.command == "EXIT" || request.command == "QUIT") {
        if (parts.size() != 1) throw LexError("SYNTAX");
        request.stop = true;
        return request;
    }
    if (request.command != "INIT" && request.command != "BUILD" &&
        request.command != "UPGRADE" && request.command != "DEMOLISH" &&
        request.command != "STEP" && request.command != "ROLLBACK" &&
        request.command != "QUERY") {
        throw LexError("COMMAND");
    }
    for (size_t index = 1; index < parts.size(); ++index) {
        const string &part = parts[index];
        size_t at = part.find('=');
        if (at == string::npos || at == 0 || at + 1 == part.size()) {
            throw LexError("SYNTAX");
        }
        string key = part.substr(0, at);
        string value = part.substr(at + 1);
        if (!allowedField(request.command, key) || request.fields.count(key) != 0) {
            throw LexError("SYNTAX");
        }
        request.fields[key] = value;
    }
    return request;
}

bool engine::hasField(const map<string, string> &fields, const string &key) {
    return fields.find(key) != fields.end();
}

i64 engine::parseInt(const map<string, string> &fields, const string &key,
                     i64 fallback, i64 low, i64 high) {
    if (!hasField(fields, key)) return fallback;
    const string &text = fields.at(key);
    if (text.empty() || text.size() > 12) throw LexError("SYNTAX");
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size()) throw LexError("SYNTAX");
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) throw LexError("SYNTAX");
    }
    i64 value = stoll(text);
    if (value < low || value > high) throw LexError("RANGE");
    return value;
}

string engine::parseIdent(const map<string, string> &fields, const string &key,
                          bool required) {
    if (!hasField(fields, key)) {
        if (required) throw LexError("SYNTAX");
        return "";
    }
    const string &text = fields.at(key);
    if (text.empty() || text.size() > 16) throw LexError("SYNTAX");
    for (unsigned char c : text) {
        if (!(isalnum(c) || c == '_' || c == '-')) throw LexError("SYNTAX");
    }
    return text;
}

string engine::parseChoice(const map<string, string> &fields, const string &key,
                           const vector<string> &valid, const string &fallback,
                           const string &errorCode) {
    if (!hasField(fields, key)) return fallback;
    string value = fields.at(key);
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    if (find(valid.begin(), valid.end(), value) == valid.end()) {
        throw LexError(errorCode);
    }
    return value;
}
