#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

bool is_alpha_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

bool is_id_char(char ch) {
    return is_alpha_char(ch) || is_digit_char(ch) || ch == '_';
}

}  // namespace

Token split_line(const string &raw) {
    Token token;
    istringstream stream(raw);
    string word;
    if (!(stream >> word)) {
        return token;
    }
    for (size_t i = 0; i < word.size(); ++i) {
        if (word[i] >= 'a' && word[i] <= 'z') {
            word[i] = static_cast<char>(word[i] - 32);
        }
    }
    token.verb = word;
    while (stream >> word) {
        token.args.push_back(word);
    }
    return token;
}

LexCode decode_int(const string &token, i64 &out) {
    if (token.empty()) {
        return LexCode::Args;
    }
    size_t start = token[0] == '-' ? 1 : 0;
    size_t digits = token.size() - start;
    if (digits == 0 || digits > 9) {
        return LexCode::Args;
    }
    for (size_t i = start; i < token.size(); ++i) {
        if (!is_digit_char(token[i])) {
            return LexCode::Args;
        }
    }
    i64 value = 0;
    for (size_t i = start; i < token.size(); ++i) {
        value = value * 10 + static_cast<i64>(token[i] - '0');
    }
    out = start == 1 ? -value : value;
    return LexCode::Ok;
}

LexCode decode_id(const string &token, string &out) {
    if (token.empty() || token.size() > 16) {
        return LexCode::Args;
    }
    for (size_t i = 0; i < token.size(); ++i) {
        if (!is_id_char(token[i])) {
            return LexCode::Args;
        }
    }
    out = token;
    return LexCode::Ok;
}

LexCode decode_uint(const string &token, i64 low, i64 high, i64 &out) {
    i64 value = 0;
    LexCode code = decode_int(token, value);
    if (code != LexCode::Ok) {
        return code;
    }
    if (value < low || value > high) {
        return LexCode::Range;
    }
    out = value;
    return LexCode::Ok;
}

LexCode decode_operands(const vector<string> &args, size_t id_count, vector<string> &ids,
                        vector<i64> &nums, const vector<Range> &ranges) {
    ids.clear();
    nums.clear();
    for (size_t i = 0; i < id_count; ++i) {
        string ident;
        LexCode code = decode_id(args[i], ident);
        if (code != LexCode::Ok) {
            return code;
        }
        ids.push_back(ident);
    }
    for (size_t j = 0; j < ranges.size(); ++j) {
        i64 value = 0;
        LexCode code = decode_uint(args[id_count + j], ranges[j].low, ranges[j].high, value);
        if (code != LexCode::Ok) {
            return code;
        }
        nums.push_back(value);
    }
    return LexCode::Ok;
}

string lex_name(LexCode code) {
    if (code == LexCode::Args) {
        return "ARGS";
    }
    if (code == LexCode::Range) {
        return "RANGE";
    }
    return "OK";
}

vector<string> read_lines(istream &in) {
    vector<string> lines;
    string line;
    while (getline(in, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }
        lines.push_back(line);
    }
    return lines;
}

}  // namespace engine
