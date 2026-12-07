#include "common.hpp"

namespace engine {

const char *const KINDS[6] = {"STAR", "PLANET", "MOON", "COMET", "ASTEROID", "DWARF"};
const int KIND_COUNT = 6;

static bool all_upper(const std::string &text) {
    if (text.empty()) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] < 'A' || text[i] > 'Z') {
            return false;
        }
    }
    return true;
}

bool lex_line(const std::string &line, Tokens &out, std::string &err) {
    out.cmd.clear();
    out.args.clear();
    std::size_t begin = 0;
    std::size_t end = line.size();
    while (begin < end && std::isspace(static_cast<unsigned char>(line[begin])) != 0) {
        ++begin;
    }
    while (end > begin && std::isspace(static_cast<unsigned char>(line[end - 1])) != 0) {
        --end;
    }
    if (begin == end) {
        return true;
    }
    std::string text = line.substr(begin, end - begin);
    std::vector<std::string> parts;
    std::size_t start = 0;
    while (true) {
        std::size_t pos = text.find(' ', start);
        std::string part = text.substr(start, pos == std::string::npos ? pos : pos - start);
        if (part.empty()) {
            err = "ERR SYNTAX";
            return false;
        }
        parts.push_back(part);
        if (pos == std::string::npos) {
            break;
        }
        start = pos + 1;
    }
    std::string cmd = parts[0];
    for (std::size_t i = 0; i < cmd.size(); ++i) {
        cmd[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(cmd[i])));
    }
    if (!all_upper(cmd)) {
        err = "ERR SYNTAX";
        return false;
    }
    out.cmd = cmd;
    out.args.assign(parts.begin() + 1, parts.end());
    return true;
}

bool lex_int(const std::string &raw, i64 low, i64 high, i64 &out, std::string &err) {
    if (raw.empty() || raw.size() > 12) {
        err = "ERR BAD_VALUE";
        return false;
    }
    for (std::size_t i = 0; i < raw.size(); ++i) {
        if (raw[i] < '0' || raw[i] > '9') {
            err = "ERR BAD_VALUE";
            return false;
        }
    }
    if (raw.size() > 1 && raw[0] == '0') {
        err = "ERR BAD_VALUE";
        return false;
    }
    i64 value = 0;
    for (std::size_t i = 0; i < raw.size(); ++i) {
        value = value * 10 + static_cast<i64>(raw[i] - '0');
    }
    if (value < low || value > high) {
        err = "ERR BAD_VALUE";
        return false;
    }
    out = value;
    return true;
}

bool lex_id(const std::string &raw, std::string &out, std::string &err) {
    if (raw.size() < 2 || raw.size() > 16 || raw[0] < 'A' || raw[0] > 'Z') {
        err = "ERR BAD_ID";
        return false;
    }
    for (std::size_t i = 1; i < raw.size(); ++i) {
        char ch = raw[i];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            err = "ERR BAD_ID";
            return false;
        }
    }
    out = raw;
    return true;
}

bool lex_name(const std::string &raw, std::string &out, std::string &err) {
    if (raw.empty() || raw.size() > 20) {
        err = "ERR BAD_NAME";
        return false;
    }
    for (std::size_t i = 0; i < raw.size(); ++i) {
        char ch = raw[i];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                  (ch >= '0' && ch <= '9') || ch == '-' || ch == '_';
        if (!ok) {
            err = "ERR BAD_NAME";
            return false;
        }
    }
    out = raw;
    return true;
}

bool lex_kind(const std::string &raw, std::string &out, std::string &err) {
    std::string upper = raw;
    for (std::size_t i = 0; i < upper.size(); ++i) {
        upper[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(upper[i])));
    }
    for (int i = 0; i < KIND_COUNT; ++i) {
        if (upper == KINDS[i]) {
            out = upper;
            return true;
        }
    }
    err = "ERR BAD_KIND";
    return false;
}

bool lex_flag(const std::string &raw, i64 &out, std::string &err) {
    if (raw == "0") {
        out = 0;
        return true;
    }
    if (raw == "1") {
        out = 1;
        return true;
    }
    err = "ERR BAD_VALUE";
    return false;
}

}  // namespace engine
