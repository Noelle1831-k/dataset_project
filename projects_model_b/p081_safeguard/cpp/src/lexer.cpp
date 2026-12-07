#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool isKey(const string &text) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    for (char ch : text) {
        if (ch < 'a' || ch > 'z') {
            return false;
        }
    }
    return true;
}

bool isSpace(char ch) {
    return std::isspace(static_cast<unsigned char>(ch)) != 0;
}

vector<string> splitWords(const string &line) {
    vector<string> parts;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && isSpace(line[pos])) {
            pos += 1;
        }
        size_t start = pos;
        while (pos < line.size() && !isSpace(line[pos])) {
            pos += 1;
        }
        if (pos > start) {
            parts.push_back(line.substr(start, pos - start));
        }
    }
    return parts;
}

}  // namespace

bool tokenize(const string &line, Parsed &out) {
    vector<string> parts = splitWords(line);
    if (parts.empty() || parts.size() - 1 > 4) {
        return false;
    }
    out.command = parts[0];
    for (char &ch : out.command) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    out.fields.values.clear();
    for (size_t index = 1; index < parts.size(); index += 1) {
        const string &part = parts[index];
        size_t splitAt = part.find('=');
        if (splitAt == string::npos) {
            return false;
        }
        if (part.find('=', splitAt + 1) != string::npos) {
            return false;
        }
        string key = part.substr(0, splitAt);
        string value = part.substr(splitAt + 1);
        if (!isKey(key) || value.empty()) {
            return false;
        }
        if (!out.fields.values.emplace(key, value).second) {
            return false;
        }
    }
    return true;
}

bool decodeId(const string &text, string &out) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    out = text;
    return true;
}

bool decodeInt(const string &text, i64 &out) {
    if (text.empty() || text.size() > 9) {
        return false;
    }
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    if (text.size() > 1 && text[0] == '0') {
        return false;
    }
    i64 value = 0;
    for (char ch : text) {
        value = value * 10 + (ch - '0');
    }
    out = value;
    return true;
}

bool checkShape(const Fields &fields, const vector<string> &allowed,
                const vector<string> &required, string &err) {
    for (const auto &entry : fields.values) {
        if (std::find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            err = "SYNTAX";
            return false;
        }
    }
    for (const string &key : required) {
        if (!fields.has(key)) {
            err = "SYNTAX";
            return false;
        }
    }
    return true;
}

}  // namespace engine
