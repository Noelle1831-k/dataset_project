#include "common.hpp"

using namespace std;

namespace engine {

string statusCode(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::Arg: return "ARG";
        case Status::Id: return "ID";
        case Status::Duplicate: return "DUPLICATE";
        case Status::NotFound: return "NOT_FOUND";
        case Status::NoHistory: return "NO_HISTORY";
        case Status::Unknown: return "UNKNOWN";
        case Status::Ok: return "OK";
    }
    return "UNKNOWN";
}

bool readCommand(const string &raw, Lexed &out) {
    const size_t first = raw.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return false;
    }
    const size_t last = raw.find_last_not_of(" \t\r\n");
    istringstream stream(raw.substr(first, last - first + 1));
    string token;
    out.fields.clear();
    if (!(stream >> out.command)) {
        return false;
    }
    for (size_t index = 0; index < out.command.size(); ++index) {
        out.command[index] = static_cast<char>(
            toupper(static_cast<unsigned char>(out.command[index])));
    }
    while (stream >> token) {
        out.fields.push_back(token);
    }
    return true;
}

bool isIdentifier(const string &text) {
    if (text.empty() || text.size() > 12 || text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    for (char ch : text) {
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9'))) {
            return false;
        }
    }
    return true;
}

bool parseInteger(const string &text, i64 &out) {
    if (text.empty() || text.size() > 18) {
        return false;
    }
    for (char ch : text) {
        if (!(ch >= '0' && ch <= '9')) {
            return false;
        }
    }
    out = static_cast<i64>(strtoll(text.c_str(), nullptr, 10));
    return true;
}

bool boundedInteger(const string &text, i64 low, i64 high, i64 &out) {
    return parseInteger(text, out) && out >= low && out <= high;
}

bool exactArity(const vector<string> &fields, size_t expected) {
    return fields.size() == expected;
}

}  // namespace engine
