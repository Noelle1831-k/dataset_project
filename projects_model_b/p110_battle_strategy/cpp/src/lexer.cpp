#include "common.hpp"

#include <cctype>

namespace engine {

using namespace std;

i64 clampValue(i64 value, i64 low, i64 high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

vector<string> splitLine(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index])) != 0) {
            index++;
        }
        const size_t start = index;
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index])) == 0) {
            index++;
        }
        if (index > start) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

bool isIntegerToken(const string &text) {
    if (text.empty()) {
        return false;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start >= text.size()) {
        return false;
    }
    if (text.size() - start > 1 && text[start] == '0') {
        return false;
    }
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

i64 decodeInt(const string &text, i64 low, i64 high) {
    if (!isIntegerToken(text)) {
        throw EngineError("TYPE");
    }
    const i64 value = static_cast<i64>(stoll(text));
    if (value < low || value > high) {
        throw EngineError("RANGE");
    }
    return value;
}

string decodeEnum(const string &text, const vector<string> &allowed) {
    for (size_t i = 0; i < allowed.size(); ++i) {
        if (allowed[i] == text) {
            return text;
        }
    }
    throw EngineError("ARG");
}

vector<Field> parseFields(const vector<string> &tokens, const vector<string> &allowed) {
    if (tokens.size() > allowed.size()) {
        throw EngineError("SYNTAX");
    }
    vector<Field> fields;
    for (size_t i = 0; i < tokens.size(); ++i) {
        const string &token = tokens[i];
        if (token.size() > MAX_TOKEN_LEN) {
            throw EngineError("SYNTAX");
        }
        const size_t equal = token.find('=');
        if (equal == string::npos) {
            throw EngineError("SYNTAX");
        }
        const string key = token.substr(0, equal);
        const string value = token.substr(equal + 1);
        if (key.empty() || value.empty()) {
            throw EngineError("SYNTAX");
        }
        bool known = false;
        for (size_t k = 0; k < allowed.size(); ++k) {
            if (allowed[k] == key) {
                known = true;
                break;
            }
        }
        if (!known) {
            throw EngineError("SYNTAX");
        }
        for (size_t k = 0; k < fields.size(); ++k) {
            if (fields[k].key == key) {
                throw EngineError("SYNTAX");
            }
        }
        Field field;
        field.key = key;
        field.value = value;
        fields.push_back(field);
    }
    return fields;
}

string requireField(const vector<Field> &fields, const string &key) {
    for (size_t i = 0; i < fields.size(); ++i) {
        if (fields[i].key == key) {
            return fields[i].value;
        }
    }
    throw EngineError("SYNTAX");
}

}  // namespace engine
