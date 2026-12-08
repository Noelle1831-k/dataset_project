#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

bool spaceChar(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

bool asciiAlnum(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
}

vector<string> splitWhitespace(const string& line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && spaceChar(line[index])) {
            ++index;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !spaceChar(line[index])) {
            ++index;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

} // namespace

bool engine::validToken(const string& text, size_t limit, bool allowDot) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (char ch : text) {
        if (asciiAlnum(ch) || ch == '_' || ch == '-') {
            continue;
        }
        if (allowDot && ch == '.') {
            continue;
        }
        return false;
    }
    return true;
}

i64 engine::decodeNonNegative(const string& raw) {
    if (raw.empty() || raw.size() > 9) {
        throw ProtocolError{"TYPE"};
    }
    for (char ch : raw) {
        if (ch < '0' || ch > '9') {
            throw ProtocolError{"TYPE"};
        }
    }
    return static_cast<i64>(stoll(raw));
}

vector<string> engine::splitTags(const string& raw) {
    vector<string> parts;
    size_t start = 0;
    while (true) {
        size_t comma = raw.find(',', start);
        parts.push_back(raw.substr(start, comma == string::npos ? string::npos : comma - start));
        if (comma == string::npos) {
            break;
        }
        start = comma + 1;
    }
    if (parts.size() > 4) {
        throw ProtocolError{"TAG"};
    }
    vector<string> seen;
    for (const string& part : parts) {
        if (!validToken(part, 12)) {
            throw ProtocolError{"TAG"};
        }
        string tag;
        for (char ch : part) {
            tag.push_back(static_cast<char>(tolower(ch)));
        }
        if (find(seen.begin(), seen.end(), tag) != seen.end()) {
            throw ProtocolError{"TAG"};
        }
        seen.push_back(tag);
    }
    return seen;
}

LexedLine engine::lexLine(const string& line) {
    LexedLine result;
    vector<string> tokens = splitWhitespace(line);
    if (tokens.empty()) {
        return result;
    }
    result.blank = false;
    for (char ch : tokens[0]) {
        result.command.push_back(static_cast<char>(toupper(ch)));
    }
    if (result.command.empty() || result.command.size() > 16) {
        throw ProtocolError{"CMD"};
    }
    for (char ch : result.command) {
        if (ch < 'A' || ch > 'Z') {
            throw ProtocolError{"CMD"};
        }
    }
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string& token = tokens[index];
        size_t eq = token.find('=');
        if (eq == string::npos || eq != token.rfind('=')) {
            throw ProtocolError{"SYNTAX"};
        }
        string key = token.substr(0, eq);
        string value = token.substr(eq + 1);
        if (key.empty() || value.empty() || key.size() > 24) {
            throw ProtocolError{"SYNTAX"};
        }
        if (key[0] < 'a' || key[0] > 'z') {
            throw ProtocolError{"SYNTAX"};
        }
        for (char ch : key) {
            if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) {
                throw ProtocolError{"SYNTAX"};
            }
        }
        for (size_t pos = 0; pos < key.size(); ++pos) {
            key[pos] = static_cast<char>(tolower(static_cast<unsigned char>(key[pos])));
        }
        if (result.fields.count(key) > 0) {
            throw ProtocolError{"ARG"};
        }
        result.fields[key] = value;
    }
    return result;
}

bool engine::hasField(const map<string, string>& fields, const string& key) {
    return fields.find(key) != fields.end();
}
