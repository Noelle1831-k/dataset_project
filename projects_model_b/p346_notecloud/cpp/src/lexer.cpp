#include "common.hpp"

using namespace std;
using namespace engine;

string engine::trim_text(const string& text) {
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

vector<string> engine::split_words(const string& text) {
    vector<string> parts;
    size_t pos = 0;
    while (pos < text.size()) {
        while (pos < text.size() && isspace(static_cast<unsigned char>(text[pos]))) {
            pos += 1;
        }
        size_t start = pos;
        while (pos < text.size() && !isspace(static_cast<unsigned char>(text[pos]))) {
            pos += 1;
        }
        if (start < pos) {
            parts.push_back(text.substr(start, pos - start));
        }
    }
    return parts;
}

bool engine::is_word(const string& text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (!isalpha(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

string engine::upper_text(const string& text) {
    string out = text;
    for (char& ch : out) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return out;
}

bool engine::int_token(const string& text) {
    size_t start = (text.size() > 0 && text[0] == '-') ? 1 : 0;
    if (start >= text.size()) {
        return false;
    }
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

i64 engine::decode_int(const string& text) {
    if (!int_token(text)) {
        throw ProtocolError("VALUE");
    }
    size_t start = text[0] == '-' ? 1 : 0;
    i64 value = 0;
    for (size_t i = start; i < text.size(); ++i) {
        i64 digit = text[i] - '0';
        if (value > (INT64_MAX - digit) / 10) {
            throw ProtocolError("VALUE");
        }
        value = value * 10 + digit;
    }
    return text[0] == '-' ? -value : value;
}

void engine::reject_unknown(const Params& params,
                            const vector<string>& allowed) {
    for (const auto& item : params) {
        if (find(allowed.begin(), allowed.end(), item.first) == allowed.end()) {
            throw ProtocolError("ARGS");
        }
    }
}

Params engine::tokenize(const string& line, string& cmd) {
    vector<string> parts = split_words(trim_text(line));
    if (parts.empty() || !is_word(parts[0])) {
        throw ProtocolError("SYNTAX");
    }
    cmd = upper_text(parts[0]);
    if (parts.size() - 1 > static_cast<size_t>(kMaxParams)) {
        throw ProtocolError("ARGS");
    }
    Params params;
    for (size_t i = 1; i < parts.size(); ++i) {
        const string& token = parts[i];
        size_t eq = token.find('=');
        if (eq == string::npos || token.find('=', eq + 1) != string::npos) {
            throw ProtocolError("SYNTAX");
        }
        string key = token.substr(0, eq);
        string value = token.substr(eq + 1);
        if (key.empty() || value.empty()) {
            throw ProtocolError("SYNTAX");
        }
        for (char& ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (params.count(key)) {
            throw ProtocolError("ARGS");
        }
        params[key] = value;
    }
    return params;
}

i64 engine::int_param(const Params& params, const string& key,
                      const vector<string>& allowed, bool required,
                      i64 fallback) {
    reject_unknown(params, allowed);
    auto it = params.find(key);
    if (it == params.end()) {
        if (required) {
            throw ProtocolError("ARGS");
        }
        return fallback;
    }
    return decode_int(it->second);
}
