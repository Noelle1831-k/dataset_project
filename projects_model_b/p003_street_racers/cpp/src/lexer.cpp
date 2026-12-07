#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string trimText(const string &raw) {
    size_t first = 0;
    while (first < raw.size() && isspace(static_cast<unsigned char>(raw[first]))) {
        ++first;
    }
    size_t last = raw.size();
    while (last > first && isspace(static_cast<unsigned char>(raw[last - 1]))) {
        --last;
    }
    return raw.substr(first, last - first);
}
}  // namespace

ParsedLine engine::tokenize(const string &raw) {
    ParsedLine parsed;
    const string text = trimText(raw);
    if (text.empty()) {
        parsed.error = "BLANK";
        return parsed;
    }
    istringstream input(text);
    string word;
    vector<string> parts;
    while (input >> word) {
        parts.push_back(word);
    }
    if (parts.empty()) {
        parsed.error = "BLANK";
        return parsed;
    }
    for (size_t i = 0; i < parts[0].size(); ++i) {
        const unsigned char ch = static_cast<unsigned char>(parts[0][i]);
        if (!isalpha(ch)) {
            parsed.error = "SYNTAX";
            return parsed;
        }
    }
    for (char ch : parts[0]) {
        parsed.command.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    for (size_t i = 1; i < parts.size(); ++i) {
        const string &part = parts[i];
        const size_t at = part.find('=');
        if (at == string::npos || part.find('=', at + 1) != string::npos) {
            parsed.error = "SYNTAX";
            return parsed;
        }
        string key = part.substr(0, at);
        const string value = part.substr(at + 1);
        if (key.empty() || value.empty() || key.size() > 32 || value.size() > 32) {
            parsed.error = "SYNTAX";
            return parsed;
        }
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        for (char ch : key) {
            if (!isalnum(static_cast<unsigned char>(ch))) {
                parsed.error = "SYNTAX";
                return parsed;
            }
        }
        if (parsed.args.count(key) != 0) {
            parsed.error = "SYNTAX";
            return parsed;
        }
        parsed.args.emplace(key, value);
    }
    return parsed;
}

bool engine::parseInteger(const string &text, int low, int high, int &out) {
    if (text.empty()) {
        return false;
    }
    const size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size() || text.size() - start > 6) {
        return false;
    }
    for (size_t i = start; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) {
            return false;
        }
    }
    const i64 value = stoll(text);
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

optional<string> engine::parseName(const string &text) {
    if (text.empty() || text.size() > 20) {
        return nullopt;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return nullopt;
        }
    }
    return text;
}

optional<string> engine::decodeChoice(const string &text,
                                      const vector<string> &choices) {
    string value = text;
    for (char &ch : value) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (find(choices.begin(), choices.end(), value) == choices.end()) {
        return nullopt;
    }
    return value;
}

bool engine::rejectExtra(const Args &args, const vector<string> &allowed) {
    for (const auto &entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            return true;
        }
    }
    return false;
}

bool engine::missing(const Args &args, const vector<string> &required) {
    for (const string &name : required) {
        if (args.count(name) == 0) {
            return true;
        }
    }
    return false;
}
