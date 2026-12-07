#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool valid_key(const string& key) {
    if (key.empty() || !islower(static_cast<unsigned char>(key[0]))) {
        return false;
    }
    for (char ch : key) {
        if (!islower(static_cast<unsigned char>(ch)) &&
            !isdigit(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

}  // namespace

string engine::lex_upper(string text) {
    for (char& ch : text) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}

i64 engine::lex_parse_int(const string& text, i64 low, i64 high, bool& ok) {
    ok = false;
    if (text.empty() || text.size() > 24) {
        return 0;
    }
    errno = 0;
    char* end = nullptr;
    const i64 value = strtoll(text.c_str(), &end, 10);
    if (errno != 0 || end == text.c_str() || *end != '\0' || value < low || value > high) {
        return 0;
    }
    ok = true;
    return value;
}

bool engine::lex_parse_word(const string& text, string& out, size_t max_len) {
    if (text.empty() || text.size() > max_len) {
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    out = lex_upper(text);
    return true;
}

bool engine::lex_parse_team(const string& text, string& out) {
    const string upper = lex_upper(text);
    if (upper != "RED" && upper != "BLUE") {
        return false;
    }
    out = upper;
    return true;
}

bool engine::lex_has(const map<string, string>& args, const string& key) {
    return args.find(key) != args.end();
}

string engine::lex_value(const map<string, string>& args, const string& key,
                         const string& fallback) {
    const auto found = args.find(key);
    return found == args.end() ? fallback : found->second;
}

string engine::lex_require(const map<string, string>& args,
                           const vector<string>& required) {
    for (const string& key : required) {
        if (!lex_has(args, key)) {
            return "ARG";
        }
    }
    return "";
}

string engine::lex_reject(const map<string, string>& args,
                          const vector<string>& allowed) {
    for (const auto& item : args) {
        bool known = false;
        for (const string& key : allowed) {
            if (item.first == key) {
                known = true;
                break;
            }
        }
        if (!known) {
            return "ARG";
        }
    }
    return "";
}

ParsedLine engine::lex_parse_line(const string& line) {
    ParsedLine result;
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty()) {
        result.blank = true;
        return result;
    }
    result.command = lex_upper(tokens.front());
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string& item = tokens[index];
        const size_t first = item.find('=');
        if (first == string::npos || item.find('=', first + 1) != string::npos) {
            result.error = "SYNTAX";
            return result;
        }
        string key = item.substr(0, first);
        const string value = item.substr(first + 1);
        for (char& ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (value.empty() || !valid_key(key)) {
            result.error = "SYNTAX";
            return result;
        }
        if (result.args.find(key) != result.args.end()) {
            result.error = "SYNTAX";
            return result;
        }
        result.args[key] = value;
    }
    return result;
}
