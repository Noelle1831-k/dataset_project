#include "common.hpp"

namespace engine {

const char *statusCode(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Duplicate: return "DUPLICATE";
        case Status::Empty: return "EMPTY";
        case Status::Range: return "RANGE";
        case Status::UnknownCmd: return "UNKNOWN_CMD";
    }
    return "SYNTAX";
}

std::string trim(const std::string &text) {
    std::size_t first = 0;
    std::size_t last = text.size();
    while (first < last && std::isspace(static_cast<unsigned char>(text[first]))) {
        first += 1;
    }
    while (last > first && std::isspace(static_cast<unsigned char>(text[last - 1]))) {
        last -= 1;
    }
    return text.substr(first, last - first);
}

std::string toLower(std::string text) {
    for (std::size_t i = 0; i < text.size(); i += 1) {
        text[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(text[i])));
    }
    return text;
}

std::vector<std::string> splitWs(const std::string &text) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (std::isspace(static_cast<unsigned char>(ch))) {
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

std::pair<std::string, std::string> splitCommand(const std::string &line) {
    std::string trimmed = trim(line);
    if (trimmed.empty()) {
        throw EngineError(Status::Syntax);
    }
    std::size_t gap = 0;
    while (gap < trimmed.size() && !std::isspace(static_cast<unsigned char>(trimmed[gap]))) {
        gap += 1;
    }
    std::string verb = trimmed.substr(0, gap);
    for (std::size_t i = 0; i < verb.size(); i += 1) {
        verb[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(verb[i])));
    }
    std::string tail = gap < trimmed.size() ? trim(trimmed.substr(gap + 1)) : "";
    return std::make_pair(verb, tail);
}

std::vector<std::string> splitPipe(const std::string &tail) {
    if (tail.find('|') == std::string::npos) {
        throw EngineError(Status::Syntax);
    }
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
        std::size_t bar = tail.find('|', start);
        if (bar == std::string::npos) {
            fields.push_back(trim(tail.substr(start)));
            break;
        }
        fields.push_back(trim(tail.substr(start, bar - start)));
        start = bar + 1;
    }
    return fields;
}

std::vector<std::pair<std::string, std::string>> parsePairs(
    const std::vector<std::string> &tokens, const std::vector<std::string> &allowed) {
    std::vector<std::pair<std::string, std::string>> pairs;
    for (const std::string &token : tokens) {
        std::size_t eq = token.find('=');
        if (eq == std::string::npos) {
            throw EngineError(Status::Syntax);
        }
        std::string key = toLower(trim(token.substr(0, eq)));
        std::string value = trim(token.substr(eq + 1));
        bool known = false;
        for (const std::string &name : allowed) {
            if (name == key) {
                known = true;
            }
        }
        if (!known) {
            throw EngineError(Status::BadArg);
        }
        for (const auto &existing : pairs) {
            if (existing.first == key) {
                throw EngineError(Status::BadArg);
            }
        }
        pairs.push_back(std::make_pair(key, value));
    }
    return pairs;
}

i64 parseInteger(const std::string &text, i64 low, i64 high, const std::string &name) {
    std::string raw = trim(text);
    std::size_t start = (!raw.empty() && raw[0] == '-') ? 1 : 0;
    if (raw.empty() || start >= raw.size()) {
        throw EngineError(Status::BadArg);
    }
    i64 value = 0;
    for (std::size_t i = start; i < raw.size(); i += 1) {
        char ch = raw[i];
        if (ch < '0' || ch > '9') {
            throw EngineError(Status::BadArg);
        }
        value = value * 10 + static_cast<i64>(ch - '0');
        if (value > 1000000000000LL) {
            throw EngineError(Status::Range);
        }
    }
    if (start == 1) {
        value = -value;
    }
    if (value < low || value > high) {
        throw EngineError(Status::Range);
    }
    (void)name;
    return value;
}

bool validId(const std::string &text) {
    std::string raw = trim(text);
    if (raw.size() < 1 || raw.size() > 64) {
        return false;
    }
    for (char ch : raw) {
        bool ok = std::isalnum(static_cast<unsigned char>(ch)) != 0 || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

std::vector<std::string> keywordList(const std::string &text) {
    std::string raw = trim(text);
    std::vector<std::string> words;
    if (raw.empty() || raw == "-") {
        return words;
    }
    std::size_t start = 0;
    while (true) {
        std::size_t semi = raw.find(';', start);
        std::string chunk = semi == std::string::npos ? raw.substr(start) : raw.substr(start, semi - start);
        std::string token = toLower(trim(chunk));
        if (!token.empty()) {
            bool seen = false;
            for (const std::string &word : words) {
                if (word == token) {
                    seen = true;
                }
            }
            if (!seen) {
                words.push_back(token);
            }
        }
        if (semi == std::string::npos) {
            break;
        }
        start = semi + 1;
    }
    return words;
}

const std::vector<std::string> &fieldKeys() {
    static const std::vector<std::string> keys = {
        "title", "author", "year", "genre", "keywords", "rating", "pages", "status"};
    return keys;
}

const std::vector<std::string> &sortKeys() {
    static const std::vector<std::string> keys = {
        "rating_desc", "rating_asc", "year_desc", "year_asc", "title_asc", "pages_asc"};
    return keys;
}

}  // namespace engine
