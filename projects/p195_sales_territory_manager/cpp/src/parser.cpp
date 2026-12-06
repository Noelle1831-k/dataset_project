#include "app.hpp"

namespace prs {

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> out;
    std::string cur;
    for (std::size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!cur.empty()) {
                out.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(ch);
        }
    }
    if (!cur.empty()) {
        out.push_back(cur);
    }
    return out;
}

void head_and_rest(const std::string &line, std::string &cmd, std::string &rest) {
    std::size_t first = line.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        cmd.clear();
        rest.clear();
        return;
    }
    std::size_t stop = line.find_first_of(" \t\r\n", first);
    if (stop == std::string::npos) {
        cmd = line.substr(first);
        rest.clear();
        return;
    }
    cmd = line.substr(first, stop - first);
    std::size_t next = line.find_first_not_of(" \t\r\n", stop);
    if (next == std::string::npos) {
        rest.clear();
        return;
    }
    rest = line.substr(next);
}

void split_fields(const std::string &rest, int count, std::vector<std::string> &fields, std::string &tail) {
    fields.clear();
    tail.clear();
    std::size_t pos = 0;
    while (static_cast<int>(fields.size()) < count) {
        while (pos < rest.size() && (rest[pos] == ' ' || rest[pos] == '\t')) {
            pos += 1;
        }
        if (pos >= rest.size()) {
            break;
        }
        std::size_t start = pos;
        while (pos < rest.size() && rest[pos] != ' ' && rest[pos] != '\t') {
            pos += 1;
        }
        fields.push_back(rest.substr(start, pos - start));
    }
    while (pos < rest.size() && (rest[pos] == ' ' || rest[pos] == '\t')) {
        pos += 1;
    }
    if (pos < rest.size()) {
        tail = rest.substr(pos);
    }
}

bool parse_int(const std::string &tok, long long &out) {
    if (tok.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool neg = false;
    if (tok[0] == '-') {
        neg = true;
        start = 1;
    } else if (tok[0] == '+') {
        return false;
    }
    if (start >= tok.size() || tok.size() - start > 14) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = start; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    if (value > MAX_ABS_INT) {
        return false;
    }
    out = neg ? -value : value;
    return true;
}

bool parse_non_negative(const std::string &tok, long long &out) {
    long long value = 0;
    if (!parse_int(tok, value)) {
        return false;
    }
    if (value < 0) {
        return false;
    }
    out = value;
    return true;
}

bool valid_id(const std::string &tok) {
    if (tok.empty() || static_cast<int>(tok.size()) > MAX_ID_LEN) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool is_digit = ch >= '0' && ch <= '9';
        bool is_upper = ch >= 'A' && ch <= 'Z';
        bool is_lower = ch >= 'a' && ch <= 'z';
        if (is_digit || is_upper || is_lower || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_region(const std::string &tok) {
    return valid_id(tok);
}

bool valid_name(const std::string &text) {
    if (text.empty() || static_cast<int>(text.size()) > MAX_NAME_LEN) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        unsigned char code = static_cast<unsigned char>(text[i]);
        if (code < 32 || code == 127) {
            return false;
        }
    }
    return true;
}

}
