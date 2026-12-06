#include "app.hpp"

const std::vector<std::string> TENSES = {"pres", "pret", "fut", "impf", "subj"};
const std::vector<std::string> PERSONS = {"1s", "2s", "3s", "1p", "2p", "3p"};
const std::vector<std::string> GROUPS = {"ar", "er", "ir", "irr"};
const std::vector<std::string> LANGS = {"es", "fr", "it", "pt"};

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> out;
    size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && std::isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        if (pos >= line.size()) {
            break;
        }
        const size_t start = pos;
        while (pos < line.size() && !std::isspace(static_cast<unsigned char>(line[pos]))) {
            pos += 1;
        }
        out.push_back(line.substr(start, pos - start));
    }
    return out;
}

int find_index(const std::string &tok, const std::vector<std::string> &table) {
    for (size_t idx = 0; idx < table.size(); idx += 1) {
        if (table[idx] == tok) {
            return static_cast<int>(idx);
        }
    }
    return -1;
}

bool is_word(const std::string &tok, int lo, int hi) {
    const int n = static_cast<int>(tok.size());
    if (n < lo || n > hi) {
        return false;
    }
    for (int i = 0; i < n; i += 1) {
        if (tok[i] < 'a' || tok[i] > 'z') {
            return false;
        }
    }
    return true;
}

bool is_id(const std::string &tok) {
    const int n = static_cast<int>(tok.size());
    if (n < 1 || n > 16) {
        return false;
    }
    const char first = tok[0];
    if (first < 'a' || first > 'z') {
        return false;
    }
    for (int i = 1; i < n; i += 1) {
        const char ch = tok[i];
        const bool low = ch >= 'a' && ch <= 'z';
        const bool digit = ch >= '0' && ch <= '9';
        if (!low && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool is_lang(const std::string &tok) {
    return find_index(tok, LANGS) >= 0;
}

bool is_group(const std::string &tok) {
    return find_index(tok, GROUPS) >= 0;
}

bool is_tense(const std::string &tok) {
    return find_index(tok, TENSES) >= 0;
}

bool is_person(const std::string &tok) {
    return find_index(tok, PERSONS) >= 0;
}

bool is_key(const std::string &tok) {
    return tok == "stem" || tok == "inf" || tok == "group";
}

bool parse_range(const std::string &tok, int lo, int hi, int &out) {
    if (tok.empty()) {
        return false;
    }
    int total = 0;
    for (size_t i = 0; i < tok.size(); i += 1) {
        const char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > hi) {
            return false;
        }
    }
    if (total < lo) {
        return false;
    }
    out = total;
    return true;
}
