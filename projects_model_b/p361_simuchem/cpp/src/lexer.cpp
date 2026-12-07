#include "common.hpp"

#include <cctype>
#include <cstdlib>
#include <sstream>

using namespace std;
using namespace engine;

namespace {

bool ascii_alnum(char ch) {
    return (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= 'a' && ch <= 'z');
}

bool valid_id(const string &text) {
    if (text.empty() || text.size() > 24 || !ascii_alnum(text[0])) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        if (!ascii_alnum(text[i]) && text[i] != '_') {
            return false;
        }
    }
    return true;
}

bool int_text(const string &text) {
    if (text.empty()) {
        return false;
    }
    size_t start = (text[0] == '-') ? 1 : 0;
    if (start == text.size()) {
        return false;
    }
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

}  // namespace

Request engine::lex_tokenize(const string &line) {
    istringstream stream(line);
    Request request;
    string word;
    if (!(stream >> request.command)) {
        throw ProtocolError("SYNTAX");
    }
    while (stream >> word) {
        size_t at = word.find('=');
        if (at == string::npos || at == 0 || at + 1 >= word.size()) {
            throw ProtocolError("SYNTAX");
        }
        string key = word.substr(0, at);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (request.fields.count(key) != 0) {
            throw ProtocolError("SYNTAX");
        }
        request.fields[key] = word.substr(at + 1);
    }
    for (char &ch : request.command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return request;
}

int engine::lex_required_int(const map<string, string> &fields,
                             const string &key, int low, int high) {
    auto found = fields.find(key);
    if (found == fields.end()) {
        throw ProtocolError("ARG");
    }
    if (!int_text(found->second)) {
        throw ProtocolError("SYNTAX");
    }
    long long value = strtoll(found->second.c_str(), nullptr, 10);
    if (value < low || value > high) {
        throw ProtocolError("RANGE");
    }
    return static_cast<int>(value);
}

int engine::lex_optional_int(const map<string, string> &fields,
                             const string &key, int low, int high,
                             int fallback) {
    if (fields.find(key) == fields.end()) {
        return fallback;
    }
    return lex_required_int(fields, key, low, high);
}

string engine::lex_id(const map<string, string> &fields) {
    auto found = fields.find("id");
    if (found == fields.end()) {
        throw ProtocolError("ARG");
    }
    if (!valid_id(found->second)) {
        throw ProtocolError("SYNTAX");
    }
    return found->second;
}

void engine::lex_require_keys(const map<string, string> &fields,
                              const vector<string> &allowed) {
    for (const auto &entry : fields) {
        bool known = false;
        for (const string &key : allowed) {
            if (key == entry.first) {
                known = true;
                break;
            }
        }
        if (!known) {
            throw ProtocolError("ARG");
        }
    }
}

string engine::lex_mode(const map<string, string> &fields,
                        const vector<string> &allowed) {
    auto found = fields.find("mode");
    if (found == fields.end()) {
        throw ProtocolError("ARG");
    }
    for (const string &mode : allowed) {
        if (mode == found->second) {
            return found->second;
        }
    }
    throw ProtocolError("ARG");
}
