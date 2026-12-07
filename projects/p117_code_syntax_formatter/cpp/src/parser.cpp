#include "app.hpp"

bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t';
}

void split_head(const std::string &line, std::string &cmd, std::string &rest) {
    std::string s = line;
    if (!s.empty() && s[s.size() - 1] == '\r') {
        s.erase(s.size() - 1);
    }
    size_t i = 0;
    while (i < s.size() && is_space_char(s[i])) {
        i += 1;
    }
    size_t j = i;
    while (j < s.size() && !is_space_char(s[j])) {
        j += 1;
    }
    size_t k = j;
    while (k < s.size() && is_space_char(s[k])) {
        k += 1;
    }
    cmd = s.substr(i, j - i);
    rest = s.substr(k);
}

void split_args(const std::string &line, std::string &cmd, std::string &arg,
                std::string &text) {
    std::string s = line;
    if (!s.empty() && s[s.size() - 1] == '\r') {
        s.erase(s.size() - 1);
    }
    size_t i = 0;
    while (i < s.size() && is_space_char(s[i])) {
        i += 1;
    }
    size_t j = i;
    while (j < s.size() && !is_space_char(s[j])) {
        j += 1;
    }
    size_t k = j;
    while (k < s.size() && is_space_char(s[k])) {
        k += 1;
    }
    size_t m = k;
    while (m < s.size() && !is_space_char(s[m])) {
        m += 1;
    }
    size_t t = m;
    if (t < s.size() && is_space_char(s[t])) {
        t += 1;
    }
    cmd = s.substr(i, j - i);
    arg = s.substr(k, m - k);
    text = s.substr(t);
}

void take_token(const std::string &rest, std::string &tok, std::string &tail) {
    size_t i = 0;
    while (i < rest.size() && is_space_char(rest[i])) {
        i += 1;
    }
    size_t j = i;
    while (j < rest.size() && !is_space_char(rest[j])) {
        j += 1;
    }
    size_t k = j;
    while (k < rest.size() && is_space_char(rest[k])) {
        k += 1;
    }
    tok = rest.substr(i, j - i);
    tail = rest.substr(k);
}

bool parse_int(const std::string &tok, long long &value) {
    value = 0;
    if (tok.empty() || tok.size() > 9) {
        return false;
    }
    size_t i = 0;
    bool neg = false;
    if (tok[0] == '+' || tok[0] == '-') {
        neg = tok[0] == '-';
        i = 1;
    }
    if (i >= tok.size()) {
        return false;
    }
    long long val = 0;
    while (i < tok.size()) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        val = val * 10 + (ch - '0');
        i += 1;
    }
    value = neg ? -val : val;
    return true;
}

bool valid_id(const std::string &s) {
    if (s.empty() || s.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < s.size(); i += 1) {
        char ch = s[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

std::string trim_copy(const std::string &s) {
    size_t begin = 0;
    size_t end = s.size();
    while (begin < end && is_space_char(s[begin])) {
        begin += 1;
    }
    while (end > begin && is_space_char(s[end - 1])) {
        end -= 1;
    }
    return s.substr(begin, end - begin);
}

std::string collapse_ws(const std::string &s) {
    std::string out;
    bool in_str = false;
    bool prev_space = false;
    for (size_t i = 0; i < s.size(); i += 1) {
        char ch = s[i];
        if (ch == '"') {
            in_str = !in_str;
            out.push_back(ch);
            prev_space = false;
        } else if (is_space_char(ch) && !in_str) {
            if (!prev_space && !out.empty()) {
                out.push_back(' ');
            }
            prev_space = true;
        } else {
            out.push_back(ch);
            prev_space = false;
        }
    }
    size_t begin = 0;
    while (begin < out.size() && out[begin] == ' ') {
        begin += 1;
    }
    size_t end = out.size();
    while (end > begin && out[end - 1] == ' ') {
        end -= 1;
    }
    return out.substr(begin, end - begin);
}

void count_braces(const std::string &s, int &opens, int &closes) {
    opens = 0;
    closes = 0;
    bool in_str = false;
    bool escape = false;
    for (size_t i = 0; i < s.size(); i += 1) {
        char ch = s[i];
        if (escape) {
            escape = false;
        } else if (ch == '\\' && in_str) {
            escape = true;
        } else if (ch == '"') {
            in_str = !in_str;
        } else if (!in_str) {
            if (ch == '{') {
                opens += 1;
            } else if (ch == '}') {
                closes += 1;
            }
        }
    }
}

bool valid_lang(const std::string &s) {
    return s == "py" || s == "js" || s == "c" || s == "cpp";
}

bool valid_brace(const std::string &s) {
    return s == "knr" || s == "allman";
}
