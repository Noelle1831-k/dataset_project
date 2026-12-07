#include "common.hpp"

namespace engine {
using namespace std;

bool is_identifier(const string &text, size_t max_length) {
    if (text.empty() || text.size() > max_length) {
        return false;
    }
    for (char ch : text) {
        unsigned char code = static_cast<unsigned char>(ch);
        if (!(isalnum(code) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool decode_int(const string &text, i64 &out) {
    if (text.empty()) {
        return false;
    }
    errno = 0;
    char *end = nullptr;
    long long parsed = strtoll(text.c_str(), &end, 10);
    if (end == text.c_str() || *end != '\0') {
        return false;
    }
    if (errno == ERANGE) {
        out = text[0] == '-' ? LLONG_MIN : LLONG_MAX;
    } else {
        out = static_cast<i64>(parsed);
    }
    return true;
}

Status validate_keys(const FieldMap &fields,
                     initializer_list<const char *> required,
                     initializer_list<const char *> optional) {
    map<string, bool> allowed;
    for (const char *key : required) {
        allowed[string(key)] = true;
        if (fields.find(string(key)) == fields.end()) {
            return Status::BadArg;
        }
    }
    for (const char *key : optional) {
        allowed[string(key)] = true;
    }
    for (const auto &entry : fields) {
        if (allowed.find(entry.first) == allowed.end()) {
            return Status::BadArg;
        }
    }
    return Status::Ok;
}

Status parse_line(const string &line, ParsedLine &out) {
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && isspace(static_cast<unsigned char>(line[begin]))) {
        begin += 1;
    }
    while (end > begin && isspace(static_cast<unsigned char>(line[end - 1]))) {
        end -= 1;
    }
    string trimmed = line.substr(begin, end - begin);
    if (trimmed.empty()) {
        return Status::Syntax;
    }
    istringstream stream(trimmed);
    string command;
    if (!(stream >> command)) {
        return Status::Syntax;
    }
    for (char ch : command) {
        if (!(ch >= 'A' && ch <= 'Z')) {
            return Status::Syntax;
        }
    }
    FieldMap fields;
    string token;
    while (stream >> token) {
        size_t split = token.find('=');
        if (split == string::npos || split == 0 || split + 1 >= token.size()) {
            return Status::Syntax;
        }
        string key = token.substr(0, split);
        string value = token.substr(split + 1);
        for (char ch : key) {
            if (!(ch >= 'a' && ch <= 'z')) {
                return Status::Syntax;
            }
        }
        if (fields.find(key) != fields.end()) {
            return Status::Syntax;
        }
        fields.emplace(key, value);
    }
    out.command = command;
    out.fields = fields;
    return Status::Ok;
}

}  // namespace engine
