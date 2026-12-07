#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
bool id_text(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
}  // namespace

ParsedLine engine::tokenize_line(const string &line) {
    ParsedLine parsed;
    istringstream stream(line);
    vector<string> parts;
    string part;
    while (stream >> part) {
        parts.push_back(part);
    }
    if (parts.empty()) {
        parsed.empty = true;
        return parsed;
    }
    if (parts.size() > 9) {
        parsed.syntax = true;
        return parsed;
    }
    string command = parts[0];
    transform(command.begin(), command.end(), command.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    parsed.command = command;
    for (size_t index = 1; index < parts.size(); ++index) {
        const string &token = parts[index];
        size_t first = token.find('=');
        if (first == string::npos || token.find('=', first + 1) != string::npos) {
            parsed.syntax = true;
            return parsed;
        }
        string key = token.substr(0, first);
        string value = token.substr(first + 1);
        transform(key.begin(), key.end(), key.begin(),
                  [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
        if (key.empty() || value.empty() || parsed.pairs.count(key) != 0) {
            parsed.syntax = true;
            return parsed;
        }
        parsed.pairs[key] = value;
    }
    return parsed;
}

Status engine::check_schema(const map<string, string> &pairs,
                            const vector<string> &required,
                            const vector<string> &optional, string &code) {
    for (const auto &entry : pairs) {
        bool allowed = find(required.begin(), required.end(), entry.first) != required.end()
            || find(optional.begin(), optional.end(), entry.first) != optional.end();
        if (!allowed) {
            code = "ARG";
            return Status::BadArg;
        }
    }
    for (const string &key : required) {
        if (pairs.count(key) == 0) {
            code = "ARG";
            return Status::BadArg;
        }
    }
    return Status::Ok;
}

IntResult engine::decode_int(const string &text, i64 low, i64 high) {
    IntResult result;
    if (text.empty() || text.size() > 9) {
        return result;
    }
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return result;
        }
    }
    i64 value = stoll(text);
    if (value < low || value > high) {
        return result;
    }
    result.status = Status::Ok;
    result.value = value;
    return result;
}

StrResult engine::decode_id(const string &text) {
    StrResult result;
    if (id_text(text)) {
        result.status = Status::Ok;
        result.value = text;
    }
    return result;
}

StrResult engine::decode_name(const string &text) {
    StrResult result;
    if (text.empty() || text.size() > 24) {
        return result;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return result;
        }
    }
    result.status = Status::Ok;
    result.value = text;
    return result;
}

StrResult engine::decode_enum(const string &text,
                              const vector<string> &allowed) {
    StrResult result;
    if (find(allowed.begin(), allowed.end(), text) != allowed.end()) {
        result.status = Status::Ok;
        result.value = text;
    }
    return result;
}

CsvResult engine::decode_csv(const string &text, size_t limit) {
    CsvResult result;
    vector<string> pieces;
    size_t start = 0;
    while (true) {
        size_t comma = text.find(',', start);
        pieces.push_back(text.substr(start, comma == string::npos
            ? string::npos : comma - start));
        if (comma == string::npos) {
            break;
        }
        start = comma + 1;
    }
    if (pieces.empty() || pieces.size() > limit) {
        return result;
    }
    for (const string &piece : pieces) {
        StrResult decoded = decode_id(piece);
        if (decoded.status != Status::Ok
            || find(result.values.begin(), result.values.end(), decoded.value)
                != result.values.end()) {
            return result;
        }
        result.values.push_back(decoded.value);
    }
    result.status = Status::Ok;
    return result;
}
