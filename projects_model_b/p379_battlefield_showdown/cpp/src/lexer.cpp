#include "common.hpp"

namespace engine {

namespace {
string trim_copy(const string &text) {
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

bool alpha_word(const string &word) {
    if (word.empty()) {
        return false;
    }
    for (char ch : word) {
        if (!std::isalpha(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}
}  // namespace

LexResult lex_parse(const string &line) {
    LexResult result;
    string text = trim_copy(line);
    if (text.empty()) {
        result.ok = true;
        return result;
    }
    std::istringstream stream(text);
    vector<string> parts;
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    if (parts.size() > 12) {
        result.code = "ERR SYNTAX";
        return result;
    }
    result.verb = parts[0];
    for (char &ch : result.verb) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    if (!alpha_word(result.verb)) {
        result.code = "ERR SYNTAX";
        return result;
    }
    for (size_t i = 1; i < parts.size(); ++i) {
        const string &item = parts[i];
        size_t equals = item.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 >= item.size()
            || item.find('=', equals + 1) != string::npos) {
            result.code = "ERR SYNTAX";
            return result;
        }
        string key = item.substr(0, equals);
        string value = item.substr(equals + 1);
        std::transform(key.begin(), key.end(), key.begin(),
                       [](unsigned char ch) { return std::tolower(ch); });
        if (key.empty() || value.empty() || result.args.count(key) != 0) {
            result.code = "ERR SYNTAX";
            return result;
        }
        result.args[key] = value;
    }
    result.ok = true;
    return result;
}

string lex_ensure_keys(const map<string, string> &args,
                       const vector<string> &allowed) {
    for (const auto &entry : args) {
        if (std::find(allowed.begin(), allowed.end(), entry.first)
            == allowed.end()) {
            return "ERR SYNTAX";
        }
    }
    return "";
}

bool lex_read_int(const map<string, string> &args, const string &key,
                  i64 low, i64 high, bool required, i64 fallback,
                  i64 &value, string &error) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (!required) {
            value = fallback;
            return true;
        }
        error = "ERR ARG";
        return false;
    }
    const string &raw = found->second;
    size_t start = 0;
    if (raw.size() > 0 && raw[0] == '-') {
        start = 1;
    }
    if (raw.size() == start) {
        error = "ERR ARG";
        return false;
    }
    for (size_t i = start; i < raw.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(raw[i]))) {
            error = "ERR ARG";
            return false;
        }
    }
    try {
        long long parsed = std::stoll(raw);
        if (parsed < low || parsed > high) {
            error = "ERR ARG";
            return false;
        }
        value = parsed;
    } catch (const std::exception &) {
        error = "ERR ARG";
        return false;
    }
    return true;
}

bool lex_read_enum(const map<string, string> &args, const string &key,
                   const vector<string> &choices, bool required,
                   const string &fallback, string &value, string &error) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (!required) {
            value = fallback;
            return true;
        }
        error = "ERR ARG";
        return false;
    }
    string upper = found->second;
    std::transform(upper.begin(), upper.end(), upper.begin(),
                   [](unsigned char ch) { return std::toupper(ch); });
    if (std::find(choices.begin(), choices.end(), upper) == choices.end()) {
        error = "ERR ARG";
        return false;
    }
    value = upper;
    return true;
}

bool lex_read_callsign(const map<string, string> &args, const string &key,
                       string &value, string &error) {
    auto found = args.find(key);
    if (found == args.end()) {
        error = "ERR ARG";
        return false;
    }
    const string &raw = found->second;
    if (raw.size() < 2 || raw.size() > 16
        || !std::isalpha(static_cast<unsigned char>(raw[0]))) {
        error = "ERR ARG";
        return false;
    }
    for (size_t i = 1; i < raw.size(); ++i) {
        char ch = raw[i];
        if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            error = "ERR ARG";
            return false;
        }
    }
    value = raw;
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char ch) { return std::toupper(ch); });
    return true;
}

}  // namespace engine
