#include "common.hpp"
using namespace std;
using namespace engine;

Request engine::parse_request(const string &line) {
    Request request;
    size_t first = line.find_first_not_of(" \t\r\n");
    if (first == string::npos) return request;
    size_t last = line.find_last_not_of(" \t\r\n");
    string text = line.substr(first, last - first + 1);
    if (text.size() > 512U) { request.error = "ERR SYNTAX"; return request; }
    istringstream scanner(text);
    string word;
    scanner >> word;
    for (char &ch : word) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    request.verb = word;
    const set<string> verbs = {"INIT", "REGISTER", "ACT", "ROLLBACK", "FILTER", "REPORT", "EXIT", "QUIT"};
    if (verbs.count(word) == 0U) { request.error = "ERR CMD"; return request; }
    while (scanner >> word) {
        size_t at = word.find('=');
        if (at == string::npos || at == 0U || at + 1U >= word.size()) {
            request.error = "ERR SYNTAX";
            return request;
        }
        string key = word.substr(0, at);
        string value = word.substr(at + 1U);
        if (request.fields.count(key) != 0U) { request.error = "ERR SYNTAX"; return request; }
        request.fields[key] = value;
    }
    return request;
}

bool engine::parse_integer(const string &raw, i64 low, i64 high, i64 &value, string &error) {
    if (raw.empty()) { error = "ERR ARG"; return false; }
    size_t start = (raw[0] == '+' || raw[0] == '-') ? 1U : 0U;
    if (start == raw.size()) { error = "ERR ARG"; return false; }
    for (size_t i = start; i < raw.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(raw[i]))) { error = "ERR ARG"; return false; }
    }
    try {
        value = stoll(raw);
    } catch (...) {
        error = "ERR ARG";
        return false;
    }
    if (value < low || value > high) { error = "ERR BOUNDS"; return false; }
    return true;
}

bool engine::parse_identifier(const string &raw, string &error) {
    if (raw.empty() || raw.size() > 12U) { error = "ERR ARG"; return false; }
    for (char ch : raw) {
        if (isalnum(static_cast<unsigned char>(ch)) == 0 && ch != '_') { error = "ERR ARG"; return false; }
    }
    return true;
}

bool engine::unknown_keys(const map<string, string> &fields, initializer_list<const char *> allowed) {
    for (const auto &pair : fields) {
        bool found = false;
        for (const char *key : allowed) if (pair.first == key) found = true;
        if (!found) return true;
    }
    return false;
}

bool engine::missing_keys(const map<string, string> &fields, initializer_list<const char *> required) {
    for (const char *key : required) if (fields.count(key) == 0U) return true;
    return false;
}
