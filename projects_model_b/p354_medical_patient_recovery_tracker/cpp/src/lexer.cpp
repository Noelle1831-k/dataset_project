#include "common.hpp"

using namespace std;
using namespace engine;

const char *engine::status_code(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::Range: return "RANGE";
        case Status::Syntax: return "SYNTAX";
        case Status::Duplicate: return "DUP_ID";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Locked: return "LOCKED";
        case Status::Empty: return "EMPTY";
        case Status::Unknown: return "UNKNOWN_CMD";
        case Status::Ok: break;
    }
    return "OK";
}

bool Lexed::has(const std::string &key) const {
    for (size_t index = 0; index < pairs.size(); ++index) {
        if (pairs[index].key == key) {
            return true;
        }
    }
    return false;
}

const std::string *Lexed::find(const std::string &key) const {
    for (size_t index = 0; index < pairs.size(); ++index) {
        if (pairs[index].key == key) {
            return &pairs[index].value;
        }
    }
    return nullptr;
}

bool engine::lex_is_int(const std::string &text) {
    size_t start = 0;
    if (!text.empty() && (text[0] == '+' || text[0] == '-')) {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    return true;
}

Lexed engine::lex_line(const std::string &line) {
    if (line.size() > 4096) {
        throw EngineError(Status::Syntax);
    }
    static const vector<string> known = {
        "REGISTER", "MILESTONE", "UPDATE", "REPORT",
        "FILTER", "LEADERBOARD", "ROLLBACK", "EXIT", "QUIT",
    };
    Lexed lexed;
    istringstream reader(line);
    string token;
    vector<string> tokens;
    while (reader >> token) {
        tokens.push_back(token);
    }
    if (tokens.empty()) {
        throw EngineError(Status::Syntax);
    }
    string head = tokens[0];
    for (size_t index = 0; index < head.size(); ++index) {
        head[index] = static_cast<char>(toupper(static_cast<unsigned char>(head[index])));
    }
    if (find(known.begin(), known.end(), head) == known.end()) {
        throw EngineError(Status::Unknown);
    }
    lexed.command = head;
    for (size_t index = 1; index < tokens.size(); ++index) {
        size_t cut = tokens[index].find('=');
        if (cut == string::npos) {
            throw EngineError(Status::Syntax);
        }
        string key = tokens[index].substr(0, cut);
        string value = tokens[index].substr(cut + 1);
        if (key.empty() || value.empty()) {
            throw EngineError(Status::Syntax);
        }
        for (size_t pos = 0; pos < key.size(); ++pos) {
            key[pos] = static_cast<char>(tolower(static_cast<unsigned char>(key[pos])));
        }
        for (size_t index2 = 0; index2 < lexed.pairs.size(); ++index2) {
            if (lexed.pairs[index2].key == key) {
                throw EngineError(Status::BadArg);
            }
        }
        LexPair pair;
        pair.key = key;
        pair.value = value;
        lexed.pairs.push_back(pair);
    }
    return lexed;
}

i64 engine::lex_int(const Lexed &lexed, const std::string &key, i64 lo, i64 hi,
            bool required, i64 fallback) {
    const string *text = lexed.find(key);
    if (text == nullptr) {
        if (required) {
            throw EngineError(Status::BadArg);
        }
        return fallback;
    }
    if (!lex_is_int(*text)) {
        throw EngineError(Status::BadArg);
    }
    i64 value = static_cast<i64>(strtoll(text->c_str(), nullptr, 10));
    if (value < lo || value > hi) {
        throw EngineError(Status::Range);
    }
    return value;
}

std::string engine::lex_word(const Lexed &lexed, const std::string &key,
                     const std::vector<std::string> &allowed, bool required,
                     const std::string &fallback) {
    const string *text = lexed.find(key);
    if (text == nullptr) {
        if (required) {
            throw EngineError(Status::BadArg);
        }
        return fallback;
    }
    string value = *text;
    for (size_t index = 0; index < value.size(); ++index) {
        value[index] = static_cast<char>(tolower(static_cast<unsigned char>(value[index])));
    }
    if (find(allowed.begin(), allowed.end(), value) == allowed.end()) {
        throw EngineError(Status::BadArg);
    }
    return value;
}

std::string engine::lex_require(const Lexed &lexed, const std::string &key) {
    const string *text = lexed.find(key);
    if (text == nullptr) {
        throw EngineError(Status::BadArg);
    }
    return *text;
}

void engine::lex_reject_extra(const Lexed &lexed, const std::vector<std::string> &allowed) {
    for (size_t index = 0; index < lexed.pairs.size(); ++index) {
        if (find(allowed.begin(), allowed.end(), lexed.pairs[index].key) == allowed.end()) {
            throw EngineError(Status::BadArg);
        }
    }
}
