#include "common.hpp"

namespace engine {

using namespace std;

string trim(const string &text) {
    const size_t first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    const size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

string upperCopy(string text) {
    for (char &character : text) {
        character = static_cast<char>(toupper(static_cast<unsigned char>(character)));
    }
    return text;
}

string lowerCopy(string text) {
    for (char &character : text) {
        character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
    }
    return text;
}

bool tokenizeLine(const string &line, ParsedLine &out) {
    const string clean = trim(line);
    if (clean.empty()) {
        return false;
    }
    vector<string> parts;
    istringstream stream(clean);
    string part;
    while (stream >> part) {
        parts.push_back(part);
    }
    if (parts.size() > 8) {
        throw ProtocolError("SYNTAX");
    }
    ParsedLine parsed;
    parsed.command = upperCopy(parts.front());
    for (size_t index = 1; index < parts.size(); ++index) {
        const string &chunk = parts[index];
        const size_t marker = chunk.find('=');
        if (marker == string::npos || marker == 0 || marker + 1 >= chunk.size()) {
            throw ProtocolError("SYNTAX");
        }
        const string key = lowerCopy(chunk.substr(0, marker));
        const string value = chunk.substr(marker + 1);
        if (parsed.fields.find(key) != parsed.fields.end()) {
            throw ProtocolError("SYNTAX");
        }
        parsed.fields.emplace(key, value);
    }
    out = parsed;
    return true;
}

i64 parseUint(const string &text) {
    if (text.empty()) {
        throw ProtocolError("ARG");
    }
    i64 value = 0;
    const i64 limit = 2000000000LL;
    for (const char character : text) {
        if (character < '0' || character > '9') {
            throw ProtocolError("ARG");
        }
        const i64 digit = character - '0';
        if (value > (limit - digit) / 10) {
            throw ProtocolError("ARG");
        }
        value = value * 10 + digit;
    }
    return value;
}

string requireField(const map<string, string> &fields, const string &key) {
    const auto item = fields.find(key);
    if (item == fields.end()) {
        throw ProtocolError("ARG");
    }
    return item->second;
}

void allowOnly(const map<string, string> &fields,
               const vector<string> &names) {
    for (const auto &entry : fields) {
        if (find(names.begin(), names.end(), entry.first) == names.end()) {
            throw ProtocolError("ARG");
        }
    }
}

} // namespace engine
