#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> toks;
    std::stringstream ss(line);
    std::string tok;
    while (ss >> tok) {
        toks.push_back(tok);
    }
    return toks;
}

bool is_int_token(const std::string &tok) {
    std::size_t start = 0;
    if (tok.empty()) {
        return false;
    }
    if (tok[0] == '-') {
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    for (std::size_t i = start; i < tok.size(); ++i) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    if (tok.size() - start > 1 && tok[start] == '0') {
        return false;
    }
    return tok.size() - start < 20;
}

bool to_cents(const std::string &tok, long long &out) {
    if (!is_int_token(tok)) {
        return false;
    }
    out = std::stoll(tok);
    return true;
}

bool valid_cat(const std::string &cat) {
    if (cat.empty() || cat.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < cat.size(); ++i) {
        char ch = cat[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_id(const std::string &ident) {
    if (ident.empty() || ident.size() > 12) {
        return false;
    }
    for (std::size_t i = 0; i < ident.size(); ++i) {
        char ch = ident[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '-' && ch != '_') {
            return false;
        }
    }
    return true;
}

bool is_command(const std::string &cmd) {
    static const char *names[] = {
        "INCOME", "EXPENSE", "DEL", "SETGOAL", "LIST",
        "REPORT", "OPTIMIZE", "SUGGEST", "UNDO", "STATS"
    };
    for (std::size_t i = 0; i < sizeof(names) / sizeof(names[0]); ++i) {
        if (cmd == names[i]) {
            return true;
        }
    }
    return false;
}

bool arity_bad(const std::string &cmd, std::size_t count) {
    if (cmd == "INCOME") {
        return count != 3;
    } else if (cmd == "EXPENSE") {
        return count != 4;
    } else if (cmd == "DEL") {
        return count != 2;
    } else if (cmd == "SETGOAL") {
        return count != 3;
    } else if (cmd == "OPTIMIZE") {
        return count != 2;
    } else if (cmd == "SUGGEST") {
        return count != 2;
    }
    return count > 2;
}
