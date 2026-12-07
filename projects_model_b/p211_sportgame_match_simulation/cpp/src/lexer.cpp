#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool name_char(char ch) {
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    return ch == '_';
}

}  // namespace

bool is_name(const string& text) {
    if (text.empty() || static_cast<int>(text.size()) > MAX_NAME_LEN) {
        return false;
    }
    for (char ch : text) {
        if (!name_char(ch)) {
            return false;
        }
    }
    return true;
}

bool parse_id(const string& text, string& out) {
    if (text.empty() || static_cast<int>(text.size()) > MAX_ID_LEN) {
        return false;
    }
    for (char ch : text) {
        if (!name_char(ch)) {
            return false;
        }
    }
    out = text;
    return true;
}

bool parse_int(const string& text, i64 low, i64 high, i64& out) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    i64 sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text.size() == 1) {
            return false;
        }
        sign = text[0] == '-' ? -1 : 1;
        index = 1;
    }
    i64 limit = sign < 0 ? -low : high;
    i64 value = 0;
    for (; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        i64 digit = static_cast<i64>(text[index] - '0');
        if (value > (limit - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    i64 result = sign * value;
    if (result < low || result > high) {
        return false;
    }
    out = result;
    return true;
}

bool parse_request(const string& line, Request& out) {
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    if (parts.empty()) {
        return false;
    }
    string command = parts[0];
    for (char& ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    Request request;
    request.command = command;
    for (size_t i = 1; i < parts.size(); ++i) {
        const string& item = parts[i];
        size_t eq = item.find('=');
        if (eq == string::npos || eq == 0 || eq == item.size() - 1) {
            return false;
        }
        string key = item.substr(0, eq);
        for (char& ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        request.params[key] = item.substr(eq + 1);
    }
    out = request;
    return true;
}

bool has_keys(const Request& request, initializer_list<const char*> keys) {
    for (const char* key : keys) {
        if (request.params.find(string(key)) == request.params.end()) {
            return false;
        }
    }
    return true;
}

bool only_keys(const Request& request, initializer_list<const char*> keys) {
    for (const auto& entry : request.params) {
        bool allowed = false;
        for (const char* key : keys) {
            if (entry.first == key) {
                allowed = true;
                break;
            }
        }
        if (!allowed) {
            return false;
        }
    }
    return true;
}

}  // namespace engine
