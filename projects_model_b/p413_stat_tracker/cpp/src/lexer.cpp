#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool validIdChar(char ch) {
    unsigned char value = static_cast<unsigned char>(ch);
    return isalnum(value) != 0 || ch == '_' || ch == '-';
}

bool validText(const string& raw, size_t maximum) {
    if (raw.empty() || raw.size() > maximum) {
        return false;
    }
    for (char ch : raw) {
        if (!validIdChar(ch)) {
            return false;
        }
    }
    return true;
}

}  // namespace

bool lexHas(const ParsedLine& parsed, const string& key) {
    return parsed.args.find(key) != parsed.args.end();
}

Status lexParse(const string& line, ParsedLine* parsed) {
    parsed->command.clear();
    parsed->args.clear();
    size_t index = 0;
    while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
        ++index;
    }
    if (index >= line.size()) {
        parsed->command.clear();
        return Status::Ok;
    }
    size_t start = index;
    while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
        ++index;
    }
    parsed->command = line.substr(start, index - start);
    for (char& ch : parsed->command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        if (index >= line.size()) {
            break;
        }
        start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        string token = line.substr(start, index - start);
        size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 >= token.size()) {
            return Status::BadArg;
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        for (char ch : key) {
            if (isupper(static_cast<unsigned char>(ch))) {
                return Status::BadArg;
            }
        }
        if (parsed->args.find(key) != parsed->args.end()) {
            return Status::BadArg;
        }
        parsed->args.emplace(key, value);
    }
    return Status::Ok;
}

Status lexUint(const string& raw, i64 limit, i64* value) {
    if (raw.empty()) {
        return Status::BadArg;
    }
    i64 parsed = 0;
    for (char ch : raw) {
        if (ch < '0' || ch > '9') {
            return Status::BadArg;
        }
        parsed = parsed * 10 + static_cast<i64>(ch - '0');
        if (parsed > limit) {
            return Status::BadArg;
        }
    }
    *value = parsed;
    return Status::Ok;
}

Status lexValidateId(const string& raw, string* value) {
    if (!validText(raw, 16)) {
        return Status::BadArg;
    }
    *value = raw;
    return Status::Ok;
}

Status lexValidateName(const string& raw, string* value) {
    if (!validText(raw, 24)) {
        return Status::BadArg;
    }
    *value = raw;
    return Status::Ok;
}

Status lexValidateSport(const string& raw, string* value) {
    if (!domainValidSport(raw)) {
        return Status::BadArg;
    }
    *value = raw;
    return Status::Ok;
}

Status lexValidateRole(const string& raw, string* value) {
    if (!domainValidRole(raw)) {
        return Status::BadArg;
    }
    *value = raw;
    return Status::Ok;
}

Status lexCheckKeys(const ParsedLine& parsed,
                    initializer_list<const char*> allowed) {
    for (const auto& item : parsed.args) {
        bool found = false;
        for (const char* key : allowed) {
            if (item.first == key) {
                found = true;
                break;
            }
        }
        if (!found) {
            return Status::BadArg;
        }
    }
    return Status::Ok;
}

}  // namespace engine
