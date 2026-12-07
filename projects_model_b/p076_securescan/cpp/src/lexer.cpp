#include "common.hpp"

using namespace std;

namespace engine {

static bool allDigits(const string &token) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    for (char ch : token) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

vector<string> lexTokenize(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() &&
               isspace(static_cast<unsigned char>(line[index])) != 0) {
            index += 1;
        }
        size_t start = index;
        while (index < line.size() &&
               isspace(static_cast<unsigned char>(line[index])) == 0) {
            index += 1;
        }
        if (index > start) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

bool lexValidId(const string &token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (char ch : token) {
        bool accepted = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                        (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!accepted) {
            return false;
        }
    }
    return true;
}

bool lexValidTarget(const string &token) {
    if (token.empty() || token.size() > 24) {
        return false;
    }
    for (char ch : token) {
        bool accepted = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                        (ch >= '0' && ch <= '9') || ch == '_' || ch == '-' ||
                        ch == '.' || ch == '/';
        if (!accepted) {
            return false;
        }
    }
    return true;
}

bool lexParseInt(const string &token, i64 low, i64 high, i64 &value) {
    if (!allDigits(token)) {
        return false;
    }
    i64 parsed = 0;
    for (char ch : token) {
        parsed = parsed * 10 + (ch - '0');
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool lexSplitKv(const string &token, string &key, string &value) {
    size_t cut = token.find('=');
    if (cut == string::npos || cut == 0 || cut + 1 >= token.size()) {
        return false;
    }
    if (token.find('=', cut + 1) != string::npos) {
        return false;
    }
    key = token.substr(0, cut);
    value = token.substr(cut + 1);
    return true;
}

bool lexSplitPredicate(const string &token, string &field,
                       string &op, string &value) {
    const char *candidates[5] = {">=", "<=", ">", "<", "="};
    size_t cut = string::npos;
    string picked;
    for (const char *candidate : candidates) {
        size_t found = token.find(candidate);
        if (found != string::npos && found > 0 &&
            (cut == string::npos || found < cut)) {
            cut = found;
            picked = candidate;
        }
    }
    if (cut == string::npos || cut + picked.size() >= token.size()) {
        return false;
    }
    field = token.substr(0, cut);
    value = token.substr(cut + picked.size());
    op = picked;
    return !field.empty() && !value.empty();
}

}  // namespace engine
