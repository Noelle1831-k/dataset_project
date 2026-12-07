#include "app.hpp"

#include <cctype>

namespace parser {

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> out;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i]))) {
            i += 1;
        }
        if (i >= line.size()) {
            break;
        }
        std::size_t j = i;
        while (j < line.size() && !std::isspace(static_cast<unsigned char>(line[j]))) {
            j += 1;
        }
        out.push_back(line.substr(i, j - i));
        i = j;
    }
    return out;
}

bool parseId(const std::string &tok, std::string &out, std::string &code) {
    if (tok.empty() || tok.size() > 16) {
        code = "ARGS";
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        ok = ok || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            code = "ARGS";
            return false;
        }
    }
    out = tok;
    return true;
}

bool parseInt(const std::string &tok, int lo, int hi, int &out, std::string &code) {
    if (tok.empty()) {
        code = "ARGS";
        return false;
    }
    std::size_t pos = 0;
    if (tok[0] == '-' || tok[0] == '+') {
        if (tok[0] == '-') {
            code = "RANGE";
            return false;
        }
        pos = 1;
    }
    if (pos >= tok.size()) {
        code = "ARGS";
        return false;
    }
    long long val = 0;
    while (pos < tok.size()) {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            code = "ARGS";
            return false;
        }
        val = val * 10 + (ch - '0');
        if (val > hi) {
            code = "RANGE";
            return false;
        }
        pos += 1;
    }
    if (val < lo) {
        code = "RANGE";
        return false;
    }
    out = static_cast<int>(val);
    return true;
}

bool parseMode(const std::string &tok, std::string &out, std::string &code) {
    const char *modes[4] = {"walk", "bike", "drive", "transit"};
    for (int i = 0; i < 4; i += 1) {
        if (tok == modes[i]) {
            out = modes[i];
            return true;
        }
    }
    code = "MODE";
    return false;
}

bool modeOrAll(const std::string &tok, std::string &out, std::string &code) {
    if (tok == "ALL") {
        out = "ALL";
        return true;
    }
    return parseMode(tok, out, code);
}

std::string cmdWord(const std::string &tok) {
    std::string out = "";
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            out.push_back(static_cast<char>(ch - 32));
        } else {
            out.push_back(ch);
        }
    }
    return out;
}

}
