#include "common.hpp"

using namespace std;

namespace engine {

namespace {
const size_t MAX_VALUE_LEN = 64;
const size_t MAX_KEY_LEN = 16;
const size_t INT_TEXT_LIMIT = 10;
}

SplitLine lex_parse_line(const string &raw) {
    SplitLine result;
    const size_t first = raw.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        result.blank = true;
        return result;
    }
    const size_t last = raw.find_last_not_of(" \t\r\n");
    string text = raw.substr(first, last - first + 1);
    size_t position = 0;
    while (position < text.size()) {
        while (position < text.size() && isspace(static_cast<unsigned char>(text[position]))) {
            position += 1;
        }
        if (position >= text.size()) {
            break;
        }
        size_t end = position;
        while (end < text.size() && !isspace(static_cast<unsigned char>(text[end]))) {
            end += 1;
        }
        result.args.push_back(text.substr(position, end - position));
        position = end;
    }
    if (result.args.empty()) {
        result.blank = true;
        return result;
    }
    result.command = result.args.front();
    for (char &character : result.command) {
        character = static_cast<char>(toupper(static_cast<unsigned char>(character)));
    }
    result.args.erase(result.args.begin());
    return result;
}

bool lex_valid_text(const string &value, size_t limit) {
    if (value.empty() || value.size() > limit) {
        return false;
    }
    for (char character : value) {
        int code = static_cast<int>(character);
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

string lex_lower(const string &value) {
    string lowered = value;
    for (char &character : lowered) {
        character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
    }
    return lowered;
}

bool lex_decode_pairs(const vector<string> &tokens, Pairs &pairs, string &error) {
    for (const string &token : tokens) {
        const size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 ||
            equals != token.rfind('=') || equals + 1 >= token.size()) {
            error = "SYNTAX";
            return false;
        }
        string key = lex_lower(token.substr(0, equals));
        string value = token.substr(equals + 1);
        if (key.size() > MAX_KEY_LEN) {
            error = "SYNTAX";
            return false;
        }
        for (char character : key) {
            if (!((character >= 'a' && character <= 'z') || character == '_')) {
                error = "SYNTAX";
                return false;
            }
        }
        if (value.size() > MAX_VALUE_LEN || !lex_valid_text(value, MAX_VALUE_LEN)) {
            error = "SYNTAX";
            return false;
        }
        if (!pairs.emplace(key, value).second) {
            error = "SYNTAX";
            return false;
        }
    }
    return true;
}

bool lex_decode_int(const string &text, i64 low, i64 high, i64 &value,
                    string &error) {
    if (text.empty() || text.size() > INT_TEXT_LIMIT) {
        error = "RANGE";
        return false;
    }
    size_t index = text[0] == '-' ? 1 : 0;
    if (index == text.size()) {
        error = "SYNTAX";
        return false;
    }
    for (size_t position = index; position < text.size(); position += 1) {
        if (text[position] < '0' || text[position] > '9') {
            error = "SYNTAX";
            return false;
        }
    }
    long long decoded = 0;
    for (size_t position = index; position < text.size(); position += 1) {
        decoded = decoded * 10 + (text[position] - '0');
    }
    if (index == 1) {
        decoded = -decoded;
    }
    if (decoded < low || decoded > high) {
        error = "RANGE";
        return false;
    }
    value = static_cast<i64>(decoded);
    return true;
}
}  // namespace engine
