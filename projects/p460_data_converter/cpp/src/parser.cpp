#include "app.hpp"

std::vector<std::string> tokenizeLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && std::isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        std::size_t start = pos;
        while (pos < line.size() && !std::isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        tokens.push_back(line.substr(start, pos - start));
    }
    return tokens;
}

bool validName(const std::string &tok) {
    if (tok.empty() || tok.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        char ch = tok[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool validFormat(const std::string &tok) {
    return tok == "csv" || tok == "tsv" || tok == "json" || tok == "xml";
}

bool validType(const std::string &tok) {
    return tok == "int" || tok == "str" || tok == "bool";
}

bool parseIndex(const std::string &tok, int *out) {
    if (tok.empty() || tok.size() > 12) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = 0; i < tok.size(); i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
        value = value * 10 + (tok[i] - '0');
    }
    *out = static_cast<int>(value);
    return true;
}

bool parseK(const std::string &tok, int *out) {
    int value = 0;
    if (!parseIndex(tok, &value)) {
        return false;
    }
    if (value > 1000000) {
        return false;
    }
    *out = value;
    return true;
}

bool coerceCell(const std::string &raw, const std::string &ctype, std::string *out) {
    if (raw == "NULL") {
        *out = "NULL";
        return true;
    }
    if (ctype == "int") {
        if (raw.empty()) {
            return false;
        }
        std::size_t pos = 0;
        if (raw[0] == '-') {
            pos = 1;
        }
        std::size_t digits = raw.size() - pos;
        if (digits < 1 || digits > 9) {
            return false;
        }
        for (std::size_t i = pos; i < raw.size(); i += 1) {
            if (raw[i] < '0' || raw[i] > '9') {
                return false;
            }
        }
        long long value = std::strtoll(raw.c_str(), NULL, 10);
        if (value < -1000000000LL || value > 1000000000LL) {
            return false;
        }
        *out = std::to_string(value);
        return true;
    }
    if (ctype == "bool") {
        std::string low = raw;
        for (std::size_t i = 0; i < low.size(); i += 1) {
            low[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(low[i])));
        }
        if (low == "1" || low == "true") {
            *out = "1";
            return true;
        }
        if (low == "0" || low == "false") {
            *out = "0";
            return true;
        }
        return false;
    }
    if (ctype == "str") {
        if (raw.empty() || raw.size() > 16) {
            return false;
        }
        for (std::size_t i = 0; i < raw.size(); i += 1) {
            char ch = raw[i];
            bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
            ok = ok || (ch >= '0' && ch <= '9') || ch == '_' || ch == '.' || ch == ':' || ch == '/' || ch == '-';
            if (!ok) {
                return false;
            }
        }
        *out = raw;
        return true;
    }
    return false;
}
