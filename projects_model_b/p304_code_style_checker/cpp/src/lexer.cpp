#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::lex_tokenize(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            ++index;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

DecodedInt engine::lex_decode_int(const string &token, i64 low, i64 high) {
    DecodedInt result;
    if (token.empty()) {
        result.error = "BAD_INT";
        return result;
    }
    size_t index = token[0] == '-' ? 1 : 0;
    if (index >= token.size()) {
        result.error = "BAD_INT";
        return result;
    }
    i64 value = 0;
    for (; index < token.size(); ++index) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            result.error = "BAD_INT";
            return result;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            value = 1000000000000LL;
        }
    }
    if (token[0] == '-') {
        value = -value;
    }
    if (value < low || value > high) {
        result.error = "BAD_RANGE";
        return result;
    }
    result.value = value;
    return result;
}

DecodedText engine::lex_decode_id(const string &token) {
    DecodedText result;
    if (token.size() < 2 || token.size() > 7 || token[0] != 'F') {
        result.error = "BAD_ID";
        return result;
    }
    for (size_t index = 1; index < token.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) {
            result.error = "BAD_ID";
            return result;
        }
    }
    result.value = token;
    return result;
}

DecodedText engine::lex_decode_lang(const string &token) {
    DecodedText result;
    string value = token;
    for (char &ch : value) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (value != "PY" && value != "JS" && value != "CPP" && value != "C") {
        result.error = "BAD_LANGUAGE";
        return result;
    }
    result.value = value;
    return result;
}

DecodedText engine::lex_decode_path(const string &token) {
    DecodedText result;
    if (token.empty() || token.size() > 120) {
        result.error = "BAD_PATH";
        return result;
    }
    if (token.front() == '/' || token.back() == '/' || token.find("//") != string::npos) {
        result.error = "BAD_PATH";
        return result;
    }
    for (char ch : token) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '/' && ch != '.' && ch != '_' && ch != '-') {
            result.error = "BAD_PATH";
            return result;
        }
    }
    result.value = token;
    return result;
}

PairResult engine::lex_parse_pairs(const vector<string> &tokens) {
    PairResult result;
    for (const string &token : tokens) {
        size_t marker = token.find('=');
        if (marker == string::npos) {
            result.error = "SYNTAX";
            return result;
        }
        string key = token.substr(0, marker);
        string value = token.substr(marker + 1);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (key.empty() || value.empty()) {
            result.error = "SYNTAX";
            return result;
        }
        for (const Pair &pair : result.pairs) {
            if (pair.key == key) {
                result.error = "SYNTAX";
                return result;
            }
        }
        result.pairs.push_back({key, value});
    }
    return result;
}

bool engine::lex_pair_has(const PairResult &parsed, const string &key) {
    for (const Pair &pair : parsed.pairs) {
        if (pair.key == key) {
            return true;
        }
    }
    return false;
}

string engine::lex_pair_get(const PairResult &parsed, const string &key) {
    for (const Pair &pair : parsed.pairs) {
        if (pair.key == key) {
            return pair.value;
        }
    }
    return "";
}
