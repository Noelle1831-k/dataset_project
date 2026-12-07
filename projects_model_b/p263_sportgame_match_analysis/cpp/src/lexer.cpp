#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string trim_text(const string& line) {
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && std::isspace(static_cast<unsigned char>(line[begin]))) {
        begin += 1;
    }
    while (end > begin && std::isspace(static_cast<unsigned char>(line[end - 1]))) {
        end -= 1;
    }
    return line.substr(begin, end - begin);
}

bool id_char(char ch) {
    return std::isalnum(static_cast<unsigned char>(ch)) != 0 || ch == '_' || ch == '-';
}

}  // namespace

Result engine::fail(const string& code) {
    Result result;
    result.ok = false;
    result.lines.push_back("ERR " + code);
    return result;
}

Result engine::success(vector<string> lines) {
    Result result;
    result.ok = true;
    result.lines = std::move(lines);
    return result;
}

ParsedLine engine::tokenize(const string& line) {
    ParsedLine parsed;
    string text = trim_text(line);
    if (text.empty() || text[0] == '#') {
        parsed.ok = true;
        return parsed;
    }
    if (static_cast<int>(text.size()) > MAX_LINE) {
        parsed.error = "LINE_TOO_LONG";
        return parsed;
    }
    istringstream stream(text);
    string token;
    while (stream >> token) {
        parsed.tokens.push_back(token);
    }
    parsed.ok = true;
    return parsed;
}

Pairs engine::parse_pairs(const vector<string>& tokens) {
    Pairs pairs;
    for (const string& token : tokens) {
        size_t pos = token.find('=');
        if (pos == string::npos || pos == 0 || pos + 1 >= token.size()) {
            pairs.error = "BAD_ARG";
            return pairs;
        }
        string key = token.substr(0, pos);
        string value = token.substr(pos + 1);
        for (char& ch : key) {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        }
        if (pairs.values.find(key) != pairs.values.end()) {
            pairs.error = "BAD_ARG";
            return pairs;
        }
        pairs.values[key] = value;
    }
    pairs.ok = true;
    return pairs;
}

bool engine::decode_int(const string& text, i64& out) {
    if (text.empty()) {
        return false;
    }
    string body = text;
    bool negative = false;
    if (body[0] == '+' || body[0] == '-') {
        negative = body[0] == '-';
        body = body.substr(1);
    }
    if (body.empty() || static_cast<int>(body.size()) > 9) {
        return false;
    }
    for (char ch : body) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    i64 value = 0;
    for (char ch : body) {
        value = value * 10 + (ch - '0');
    }
    if (value > INT_MAG_LIMIT) {
        return false;
    }
    out = negative ? -value : value;
    return true;
}

bool engine::valid_id(const string& text) {
    if (text.empty() || static_cast<int>(text.size()) > MAX_ID_LEN) {
        return false;
    }
    for (char ch : text) {
        if (!id_char(ch)) {
            return false;
        }
    }
    return true;
}

bool engine::valid_word(const string& text) {
    if (text.empty() || static_cast<int>(text.size()) > MAX_TOKEN_LEN) {
        return false;
    }
    for (char ch : text) {
        if (!id_char(ch)) {
            return false;
        }
    }
    return true;
}

string engine::normalize_id(const string& text) {
    string out = text;
    for (char& ch : out) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return out;
}

string engine::normalize_word(const string& text) {
    string out = text;
    for (char& ch : out) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return out;
}

string engine::command_of(const vector<string>& tokens) {
    if (tokens.empty()) {
        return "";
    }
    return normalize_id(tokens[0]);
}

string engine::reject_unknown_keys(const map<string, string>& values,
                                   const vector<string>& allowed) {
    for (const auto& entry : values) {
        if (std::find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            return "UNKNOWN_FIELD";
        }
    }
    return "";
}
