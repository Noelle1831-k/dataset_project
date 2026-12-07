#include "common.hpp"

namespace engine {

std::string toUpper(const std::string &text) {
    std::string out = text;
    for (size_t i = 0; i < out.size(); ++i) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 32);
        }
    }
    return out;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

Status parsePairs(const std::vector<std::string> &args, std::vector<Pair> &out) {
    out.clear();
    for (size_t i = 0; i < args.size(); ++i) {
        const std::string &tok = args[i];
        size_t at = tok.find('=');
        if (at == std::string::npos || at == 0 || at + 1 >= tok.size()) {
            return Status::Syntax;
        }
        std::string key = tok.substr(0, at);
        for (size_t k = 0; k < key.size(); ++k) {
            key[k] = static_cast<char>(std::tolower(key[k]));
        }
        for (size_t k = 0; k < out.size(); ++k) {
            if (out[k].key == key) {
                return Status::Syntax;
            }
        }
        Pair pair;
        pair.key = key;
        pair.value = tok.substr(at + 1);
        out.push_back(pair);
    }
    return Status::Ok;
}

Status parseInt(const std::string &raw, i64 &out) {
    if (raw.empty()) {
        return Status::BadArg;
    }
    size_t i = 0;
    bool negative = false;
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        i = 1;
    }
    if (i >= raw.size()) {
        return Status::BadArg;
    }
    i64 value = 0;
    for (; i < raw.size(); ++i) {
        if (raw[i] < '0' || raw[i] > '9') {
            return Status::BadArg;
        }
        value = value * 10 + (raw[i] - '0');
        if (value > 1000000000000LL) {
            return Status::BadArg;
        }
    }
    out = negative ? -value : value;
    return Status::Ok;
}

Status parseEnum(const std::string &raw, std::string &out) {
    if (raw.empty()) {
        return Status::BadArg;
    }
    out = toUpper(raw);
    return Status::Ok;
}

bool inRange(i64 value, i64 low, i64 high) {
    return value >= low && value <= high;
}

const std::string *lookup(const std::vector<Pair> &pairs, const char *key) {
    for (size_t i = 0; i < pairs.size(); ++i) {
        if (pairs[i].key == key) {
            return &pairs[i].value;
        }
    }
    return nullptr;
}

bool keysAllowed(const std::vector<Pair> &pairs, std::initializer_list<const char *> allowed) {
    for (size_t i = 0; i < pairs.size(); ++i) {
        bool found = false;
        for (const char *name : allowed) {
            if (pairs[i].key == name) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

bool keysRequired(const std::vector<Pair> &pairs, std::initializer_list<const char *> required) {
    for (const char *name : required) {
        if (lookup(pairs, name) == nullptr) {
            return false;
        }
    }
    return true;
}

std::string num(i64 value) {
    char buffer[32];
    std::snprintf(buffer, sizeof(buffer), "%lld", value);
    return std::string(buffer);
}

}  // namespace engine
