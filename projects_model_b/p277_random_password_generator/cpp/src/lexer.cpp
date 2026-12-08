#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool asciiAlpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

bool asciiDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool keyText(const string& text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (!(asciiAlpha(ch) || asciiDigit(ch) || ch == '_')) {
            return false;
        }
    }
    return true;
}

}  // namespace

ParsedLine engine::tokenize(const string& line) {
    istringstream stream(line);
    string first;
    if (!(stream >> first)) {
        fail(Status::Syntax, "empty command");
    }
    ParsedLine parsed;
    parsed.verb = first;
    for (char& ch : parsed.verb) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        if (!asciiAlpha(ch)) {
            fail(Status::Syntax, "bad command token");
        }
    }
    string word;
    while (stream >> word) {
        size_t firstEq = word.find('=');
        if (firstEq == string::npos || word.rfind('=') != firstEq) {
            fail(Status::Syntax, "expected key=value");
        }
        string key = word.substr(0, firstEq);
        string raw = word.substr(firstEq + 1);
        for (char& ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (!keyText(key) || raw.empty()) {
            fail(Status::Syntax, "bad key or value");
        }
        if (parsed.values.count(key) > 0) {
            fail(Status::BadArg, "duplicate key " + key);
        }
        parsed.values[key] = raw;
    }
    return parsed;
}

int engine::parseInteger(const map<string, string>& values, const string& key,
                         int low, int high, bool required, int defaultValue) {
    auto found = values.find(key);
    if (found == values.end()) {
        if (required) {
            fail(Status::BadArg, "missing " + key);
        }
        return defaultValue;
    }
    const string& raw = found->second;
    for (char ch : raw) {
        if (!asciiDigit(ch)) {
            fail(Status::BadArg, key + " must be an integer");
        }
    }
    if (raw.size() > 1 && raw[0] == '0') {
        fail(Status::BadArg, key + " has a leading zero");
    }
    long long number = 0;
    try {
        number = stoll(raw);
    } catch (const exception&) {
        fail(Status::BadArg, key + " is not numeric");
    }
    if (number < low || number > high) {
        fail(Status::Range, key + " out of range");
    }
    return static_cast<int>(number);
}

int engine::parseBool(const map<string, string>& values, const string& key,
                      bool required, int defaultValue) {
    auto found = values.find(key);
    if (found == values.end()) {
        if (required) {
            fail(Status::BadArg, "missing " + key);
        }
        return defaultValue;
    }
    if (found->second == "0") {
        return 0;
    }
    if (found->second == "1") {
        return 1;
    }
    fail(Status::BadArg, key + " must be 0 or 1");
}

string engine::parseId(const map<string, string>& values, const string& key,
                       bool required) {
    auto found = values.find(key);
    if (found == values.end()) {
        if (required) {
            fail(Status::BadArg, "missing " + key);
        }
        return "";
    }
    const string& raw = found->second;
    if (raw.empty() || raw.size() > 32) {
        fail(Status::Range, "id length out of range");
    }
    for (char ch : raw) {
        if (!(asciiAlpha(ch) || asciiDigit(ch) || ch == '_' || ch == '-')) {
            fail(Status::BadArg, "id contains forbidden characters");
        }
    }
    return raw;
}

void engine::rejectUnknown(const map<string, string>& values,
                           const vector<string>& allowed) {
    for (const auto& pair : values) {
        if (find(allowed.begin(), allowed.end(), pair.first) == allowed.end()) {
            fail(Status::BadArg, "unknown key " + pair.first);
        }
    }
}
