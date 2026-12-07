#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool key_char(char ch, bool first) {
    if (first) {
        return ch >= 'a' && ch <= 'z';
    }
    return (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
}

bool command_char(char ch) {
    return ch >= 'A' && ch <= 'Z';
}

}  // namespace

ParsedLine engine::parse_line(const string &raw) {
    string line = raw;
    while (!line.empty() && isspace(static_cast<unsigned char>(line.back()))) {
        line.pop_back();
    }
    while (!line.empty() && isspace(static_cast<unsigned char>(line.front()))) {
        line.erase(line.begin());
    }
    if (line.empty()) {
        return ParsedLine{};
    }
    if (line.size() > 512) {
        throw AppError(Status::Syntax);
    }
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    if (tokens.size() > 14) {
        throw AppError(Status::Syntax);
    }
    for (char ch : tokens[0]) {
        if (!command_char(ch)) {
            throw AppError(Status::Syntax);
        }
    }
    ParsedLine parsed;
    parsed.name = tokens[0];
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string &item = tokens[index];
        size_t equals = item.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 >= item.size()) {
            throw AppError(Status::Syntax);
        }
        if (item.find('=', equals + 1) != string::npos) {
            throw AppError(Status::Syntax);
        }
        string key = item.substr(0, equals);
        for (size_t pos = 0; pos < key.size(); ++pos) {
            if (!key_char(key[pos], pos == 0)) {
                throw AppError(Status::Syntax);
            }
        }
        if (parsed.pairs.count(key) != 0) {
            throw AppError(Status::Syntax);
        }
        parsed.pairs[key] = item.substr(equals + 1);
    }
    return parsed;
}

bool engine::has_key(const KeyMap &pairs, const string &key) {
    return pairs.find(key) != pairs.end();
}

i64 engine::decode_int(const string &value, i64 low, i64 high) {
    if (value.empty() || value.size() > 12) {
        throw AppError(Status::BadArg);
    }
    size_t start = 0;
    if (value[0] == '-') {
        if (value.size() == 1) {
            throw AppError(Status::BadArg);
        }
        start = 1;
    }
    for (size_t index = start; index < value.size(); ++index) {
        if (value[index] < '0' || value[index] > '9') {
            throw AppError(Status::BadArg);
        }
    }
    errno = 0;
    long long number = strtoll(value.c_str(), nullptr, 10);
    if (errno == ERANGE || number < low || number > high) {
        throw AppError(Status::BadArg);
    }
    return static_cast<i64>(number);
}

string engine::decode_id(const string &value) {
    if (value.empty() || value.size() > 24) {
        throw AppError(Status::BadArg);
    }
    for (char ch : value) {
        bool valid = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                     (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!valid) {
            throw AppError(Status::BadArg);
        }
    }
    return value;
}

string engine::decode_lang(const string &value) {
    if (value.size() < 2 || value.size() > 4) {
        throw AppError(Status::BadArg);
    }
    for (char ch : value) {
        if (ch < 'A' || ch > 'Z') {
            throw AppError(Status::BadArg);
        }
    }
    return value;
}

string engine::decode_text(const string &value) {
    if (value.empty() || value.size() > 48) {
        throw AppError(Status::BadArg);
    }
    for (char ch : value) {
        int code = static_cast<int>(static_cast<unsigned char>(ch));
        if (code < 33 || code > 126) {
            throw AppError(Status::BadArg);
        }
    }
    return value;
}

string engine::decode_choice(const string &value, const vector<string> &choices) {
    for (const string &choice : choices) {
        if (value == choice) {
            return value;
        }
    }
    throw AppError(Status::BadArg);
}
