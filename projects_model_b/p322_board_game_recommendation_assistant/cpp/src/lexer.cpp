#include "common.hpp"
#include <cctype>

using namespace std;

namespace engine {
static bool integer_text(const string& raw) {
    string body = raw;
    if (!body.empty() && body[0] == '-') body = body.substr(1);
    if (body.empty() || body.size() > 12) return false;
    for (char ch : body) {
        if (ch < '0' || ch > '9') return false;
    }
    return true;
}

ParsedLine parse_line(const string& raw) {
    size_t first = 0;
    while (first < raw.size() && isspace(static_cast<unsigned char>(raw[first]))) ++first;
    size_t last = raw.size();
    while (last > first && isspace(static_cast<unsigned char>(raw[last - 1]))) --last;
    if (first == last) return {};
    istringstream stream(raw.substr(first, last - first));
    string head;
    stream >> head;
    for (char& ch : head) {
        if (ch >= 'a' && ch <= 'z') ch = static_cast<char>(ch - 'a' + 'A');
    }
    for (char ch : head) {
        if (ch < 'A' || ch > 'Z') throw ProtocolError{"SYNTAX", ""};
    }
    map<string, string> args;
    string field;
    while (stream >> field) {
        size_t split = field.find('=');
        if (split == string::npos) throw ProtocolError{"SYNTAX", ""};
        string key = field.substr(0, split);
        string value = field.substr(split + 1);
        if (key.empty() || value.empty()) throw ProtocolError{"SYNTAX", ""};
        for (char& ch : key) {
            if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
        }
        for (char ch : key) {
            if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_'))
                throw ProtocolError{"SYNTAX", ""};
        }
        if (args.count(key) != 0) throw ProtocolError{"DUP_KEY", key};
        args[key] = value;
    }
    return ParsedLine{true, head, args};
}

void ensure_allowed(const map<string, string>& args, const vector<string>& allowed) {
    for (const auto& entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end())
            throw ProtocolError{"UNKNOWN_KEY", entry.first};
    }
}

void ensure_required(const map<string, string>& args, const vector<string>& required) {
    for (const string& key : required) {
        if (args.count(key) == 0) throw ProtocolError{"MISSING", key};
    }
}

i64 decode_int(const map<string, string>& args, const string& key, bool required, i64 fallback) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (required) throw ProtocolError{"MISSING", key};
        return fallback;
    }
    if (!integer_text(found->second)) throw ProtocolError{"BAD_TYPE", key};
    return stoll(found->second);
}
}
