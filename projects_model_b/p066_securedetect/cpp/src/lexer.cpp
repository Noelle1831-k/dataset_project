#include "common.hpp"
using namespace std;
using namespace engine;

string engine::upper_copy(string value) {
    for (char& character : value) {
        if (character >= 'a' && character <= 'z') {
            character = static_cast<char>(character - 32);
        }
    }
    return value;
}

string engine::lower_copy(string value) {
    for (char& character : value) {
        if (character >= 'A' && character <= 'Z') {
            character = static_cast<char>(character + 32);
        }
    }
    return value;
}

bool engine::contains_key(const Args& args, const string& key) {
    return args.find(key) != args.end();
}

void engine::check_args(const Args& args, const vector<string>& allowed,
                        const vector<string>& required) {
    for (const auto& entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw ProtocolError{"ARG_UNKNOWN"};
        }
    }
    for (const string& key : required) {
        if (!contains_key(args, key)) {
            throw ProtocolError{"ARG_MISSING"};
        }
    }
}

bool engine::tokenize(const string& line, string& command, Args& args) {
    istringstream stream(line);
    string piece;
    if (!(stream >> piece)) {
        return false;
    }
    command = upper_copy(piece);
    args.clear();
    while (stream >> piece) {
        const size_t equals = piece.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 == piece.size()) {
            throw ProtocolError{"SYNTAX"};
        }
        const string key = lower_copy(piece.substr(0, equals));
        if (contains_key(args, key)) {
            throw ProtocolError{"ARG_DUP"};
        }
        args[key] = piece.substr(equals + 1);
    }
    return true;
}

static bool digits_after(const string& value, size_t start) {
    if (start >= value.size()) {
        return false;
    }
    for (size_t index = start; index < value.size(); index += 1) {
        if (value[index] < '0' || value[index] > '9') {
            return false;
        }
    }
    return true;
}

i64 engine::parse_integer(const string& value, i64 low, i64 high) {
    const size_t start = (!value.empty() && value[0] == '-') ? 1 : 0;
    if (!digits_after(value, start)) {
        throw ProtocolError{"SYNTAX"};
    }
    i64 number = 0;
    try {
        number = stoll(value);
    } catch (const exception&) {
        throw ProtocolError{"SYNTAX"};
    }
    if (number < low || number > high) {
        throw ProtocolError{"RANGE"};
    }
    return number;
}

static bool valid_id_char(char character, bool first) {
    const bool alpha = (character >= 'A' && character <= 'Z') ||
                       (character >= 'a' && character <= 'z') ||
                       (character >= '0' && character <= '9');
    if (first) {
        return alpha;
    }
    return alpha || character == '_' || character == '-';
}

string engine::parse_identifier(const string& value) {
    if (value.empty() || value.size() > 24 || !valid_id_char(value[0], true)) {
        throw ProtocolError{"VALUE"};
    }
    for (size_t index = 1; index < value.size(); index += 1) {
        if (!valid_id_char(value[index], false)) {
            throw ProtocolError{"VALUE"};
        }
    }
    return upper_copy(value);
}

string engine::parse_word(const string& value) {
    if (value.empty() || value.size() > 32) {
        throw ProtocolError{"VALUE"};
    }
    for (char character : value) {
        const bool allowed = (character >= 'A' && character <= 'Z') ||
                             (character >= 'a' && character <= 'z') ||
                             (character >= '0' && character <= '9') ||
                             character == '_' || character == '-' || character == '.';
        if (!allowed) {
            throw ProtocolError{"VALUE"};
        }
    }
    return value;
}

string engine::parse_status(const string& value) {
    const string status = upper_copy(value);
    if (status != "OPEN" && status != "MITIGATED" && status != "IGNORED") {
        throw ProtocolError{"VALUE"};
    }
    return status;
}
