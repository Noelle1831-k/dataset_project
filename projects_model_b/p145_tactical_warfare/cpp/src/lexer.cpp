#include "common.hpp"
#include <cerrno>
#include <cctype>
#include <sstream>

using namespace std;
using namespace engine;

bool Parsed::has(const string &key) const {
    return args.find(key) != args.end();
}

string Parsed::get(const string &key, const string &fallback) const {
    auto found = args.find(key);
    return found == args.end() ? fallback : found->second;
}

bool Parsed::only(const vector<string> &allowed) const {
    for (const auto &entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            return false;
        }
    }
    return true;
}

Status Parsed::integer(const string &key, int &out, bool required,
                       int fallback, int low, int high) const {
    auto found = args.find(key);
    if (found == args.end()) {
        if (required) {
            return Status::Syntax;
        }
        out = fallback;
        return Status::Ok;
    }
    const string &text = found->second;
    if (text.empty()) {
        return Status::BadArg;
    }
    char *end = nullptr;
    errno = 0;
    long long value = strtoll(text.c_str(), &end, 10);
    if (errno == ERANGE || end == text.c_str() || *end != '\0' ||
        value < numeric_limits<int>::min() || value > numeric_limits<int>::max()) {
        return Status::BadArg;
    }
    if (value < low || value > high) {
        return Status::BadArg;
    }
    out = static_cast<int>(value);
    return Status::Ok;
}

static bool ascii_alpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool lower_alpha(char ch) {
    return ch >= 'a' && ch <= 'z';
}

Status engine::lex_parse_line(const string &line, Parsed &out) {
    out.command.clear();
    out.args.clear();
    size_t begin = 0;
    while (begin < line.size() && isspace(static_cast<unsigned char>(line[begin]))) {
        begin += 1;
    }
    if (begin == line.size()) {
        return Status::Empty;
    }
    vector<string> fields;
    while (begin < line.size()) {
        while (begin < line.size() &&
               isspace(static_cast<unsigned char>(line[begin]))) {
            begin += 1;
        }
        if (begin == line.size()) {
            break;
        }
        size_t end = begin;
        while (end < line.size() &&
               !isspace(static_cast<unsigned char>(line[end]))) {
            end += 1;
        }
        fields.push_back(line.substr(begin, end - begin));
        begin = end;
    }
    if (fields.size() > 13) {
        return Status::Syntax;
    }
    if (fields[0].size() > 24 || fields[0].empty()) {
        return Status::Syntax;
    }
    for (char ch : fields[0]) {
        if (!ascii_alpha(ch)) {
            return Status::Syntax;
        }
    }
    out.command = fields[0];
    for (size_t index = 1; index < fields.size(); ++index) {
        const string &field = fields[index];
        if (field.size() > 64) {
            return Status::Syntax;
        }
        size_t equals = field.find('=');
        if (equals == string::npos || equals == 0 ||
            equals != field.rfind('=') || equals + 1 == field.size()) {
            return Status::Syntax;
        }
        string key = field.substr(0, equals);
        string value = field.substr(equals + 1);
        for (char ch : key) {
            if (!lower_alpha(ch)) {
                return Status::Syntax;
            }
        }
        if (out.args.count(key) != 0) {
            return Status::Syntax;
        }
        out.args[key] = value;
    }
    return Status::Ok;
}
