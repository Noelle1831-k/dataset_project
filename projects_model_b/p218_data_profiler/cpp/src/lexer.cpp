#include "common.hpp"

using namespace std;
using namespace engine;

string engine::upperText(string text) {
    for (char &ch : text) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}

ParsedLine engine::tokenizeLine(const string &line) {
    ParsedLine parsed;
    istringstream stream(line);
    string first;
    if (!(stream >> first)) {
        return parsed;
    }
    parsed.command = upperText(first);
    string raw;
    while (stream >> raw) {
        if (count(raw.begin(), raw.end(), '=') != 1) {
            throw ProtocolError("BAD_ARG");
        }
        size_t split = raw.find('=');
        string key = raw.substr(0, split);
        string value = raw.substr(split + 1);
        key = upperText(key);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (key.empty() || value.empty() || parsed.params.count(key) != 0) {
            throw ProtocolError("BAD_ARG");
        }
        parsed.params[key] = value;
    }
    return parsed;
}

i64 engine::decodeInt64(const string &text, const string &name, i64 minimum, i64 maximum) {
    if (text.empty()) {
        throw ProtocolError("BAD_ARG");
    }
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start == text.size()) {
        throw ProtocolError("BAD_ARG");
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            throw ProtocolError("BAD_ARG");
        }
    }
    i64 value = 0;
    try {
        value = stoll(text);
    } catch (const exception &) {
        throw ProtocolError("BAD_ARG");
    }
    if (value < minimum) {
        throw ProtocolError("BAD_ARG");
    }
    if (value > maximum) {
        throw ProtocolError(name == "index" ? "NOT_FOUND" : "BAD_ARG");
    }
    return value;
}

optional<i64> engine::decodeValue(const string &text) {
    if (upperText(text) == "NA") {
        return nullopt;
    }
    return decodeInt64(text, "value");
}

void engine::requireKeys(const Params &params, initializer_list<const char *> keys) {
    for (const char *key : keys) {
        if (params.count(key) == 0) {
            throw ProtocolError("BAD_ARG");
        }
    }
}

void engine::rejectUnknown(const Params &params, initializer_list<const char *> allowed) {
    for (const auto &entry : params) {
        bool found = false;
        for (const char *key : allowed) {
            if (entry.first == key) {
                found = true;
                break;
            }
        }
        if (!found) {
            throw ProtocolError("BAD_ARG");
        }
    }
}

string engine::decodeId(const string &text) {
    if (text.empty() || text.size() > 48) {
        throw ProtocolError("BAD_ARG");
    }
    for (char ch : text) {
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) {
            throw ProtocolError("BAD_ARG");
        }
    }
    return text;
}

string engine::decodeLabel(const string &text) {
    if (text.empty() || text.size() > 64) {
        throw ProtocolError("BAD_ARG");
    }
    for (char ch : text) {
        if (isspace(static_cast<unsigned char>(ch)) || ch == '=') {
            throw ProtocolError("BAD_ARG");
        }
    }
    return text;
}
