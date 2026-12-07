#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::splitWhitespace(const string& line) {
    vector<string> parts;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    return parts;
}

bool Command::has(const string& key) const {
    for (const Field& field : fields) {
        if (field.key == key) {
            return true;
        }
    }
    return false;
}

const string* Command::find(const string& key) const {
    for (const Field& field : fields) {
        if (field.key == key) {
            return &field.value;
        }
    }
    return nullptr;
}

bool engine::isValidId(const string& text) {
    if (text.empty() || text.size() > kMaxIdLen) {
        return false;
    }
    for (size_t index = 0; index < text.size(); ++index) {
        char ch = text[index];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

Command engine::tokenizeLine(const string& line) {
    vector<string> parts = splitWhitespace(line);
    if (parts.empty()) {
        throw ParseError(Status::Syntax);
    }
    Command cmd;
    cmd.name = parts[0];
    for (size_t index = 0; index < cmd.name.size(); ++index) {
        cmd.name[index] = static_cast<char>(
            toupper(static_cast<unsigned char>(cmd.name[index])));
    }
    for (size_t index = 1; index < parts.size(); ++index) {
        const string& token = parts[index];
        size_t cut = token.find('=');
        if (cut == string::npos || cut == 0) {
            throw ParseError(Status::Syntax);
        }
        if (token.find('=', cut + 1) != string::npos) {
            throw ParseError(Status::Syntax);
        }
        string key = token.substr(0, cut);
        string value = token.substr(cut + 1);
        if (value.empty() || cmd.has(key)) {
            throw ParseError(Status::Syntax);
        }
        cmd.fields.push_back(Field{key, value});
    }
    return cmd;
}

i64 engine::parseInteger(const string& text, i64 low, i64 high) {
    if (text.empty()) {
        throw ParseError(Status::BadArg);
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (start == text.size()) {
        throw ParseError(Status::BadArg);
    }
    i64 value = 0;
    for (size_t index = start; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            throw ParseError(Status::BadArg);
        }
        if (value > 1000000000000000LL) {
            throw ParseError(Status::Range);
        }
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw ParseError(Status::Range);
    }
    return value;
}

const string& engine::requireField(const Command& cmd, const string& key) {
    const string* value = cmd.find(key);
    if (value == nullptr) {
        throw ParseError(Status::BadArg);
    }
    return *value;
}

i64 engine::requireInt(const Command& cmd, const string& key, i64 low, i64 high) {
    return parseInteger(requireField(cmd, key), low, high);
}

i64 engine::optionalInt(const Command& cmd, const string& key, i64 low, i64 high,
                        i64 fallback) {
    const string* value = cmd.find(key);
    if (value == nullptr) {
        return fallback;
    }
    return parseInteger(*value, low, high);
}

void engine::rejectUnknown(const Command& cmd, const vector<string>& allowed) {
    for (const Field& field : cmd.fields) {
        if (find(allowed.begin(), allowed.end(), field.key) == allowed.end()) {
            throw ParseError(Status::BadArg);
        }
    }
}
