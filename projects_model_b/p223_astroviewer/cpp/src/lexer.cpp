#include "common.hpp"

namespace engine {

void fail(const std::string &code) {
    throw Fault{code};
}

std::string to_upper(const std::string &text) {
    std::string out = text;
    for (std::size_t i = 0; i < out.size(); ++i) {
        char ch = out[i];
        if (ch >= 'a' && ch <= 'z') {
            out[i] = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return out;
}

std::string itos(i64 value) {
    return std::to_string(value);
}

namespace lex {

namespace {
constexpr std::size_t MAX_TOKENS = 16;
const std::string ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";
const std::string WORD_CHARS = ID_CHARS + ".-";

bool charset_ok(const std::string &text, const std::string &allowed, std::size_t lo, std::size_t hi) {
    if (text.size() < lo || text.size() > hi) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (allowed.find(text[i]) == std::string::npos) {
            return false;
        }
    }
    return true;
}
}  // namespace

std::vector<std::string> tokenize(const std::string &line) {
    std::size_t first = 0;
    std::size_t last = line.size();
    while (first < last && std::isspace(static_cast<unsigned char>(line[first])) != 0) {
        ++first;
    }
    while (last > first && std::isspace(static_cast<unsigned char>(line[last - 1])) != 0) {
        --last;
    }
    std::string text = line.substr(first, last - first);
    if (text.empty()) {
        return {};
    }
    if (text.size() > 512) {
        fail("SYNTAX");
    }
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < text.size()) {
        while (index < text.size() && std::isspace(static_cast<unsigned char>(text[index])) != 0) {
            ++index;
        }
        if (index >= text.size()) {
            break;
        }
        std::size_t start = index;
        while (index < text.size() && std::isspace(static_cast<unsigned char>(text[index])) == 0) {
            ++index;
        }
        tokens.push_back(text.substr(start, index - start));
        if (tokens.size() > MAX_TOKENS) {
            fail("SYNTAX");
        }
    }
    return tokens;
}

i64 decode_int(const std::string &raw, i64 lo, i64 hi) {
    std::string body = raw;
    bool negative = false;
    if (!body.empty() && body[0] == '-') {
        negative = true;
        body.erase(0, 1);
    }
    if (body.empty() || body.size() > 6) {
        fail("SYNTAX");
    }
    for (std::size_t i = 0; i < body.size(); ++i) {
        if (body[i] < '0' || body[i] > '9') {
            fail("SYNTAX");
        }
    }
    i64 magnitude = std::strtoll(body.c_str(), nullptr, 10);
    i64 value = negative ? -magnitude : magnitude;
    if (value < lo || value > hi) {
        fail("RANGE");
    }
    return value;
}

std::string decode_id(const std::string &raw) {
    if (!charset_ok(raw, ID_CHARS, 1, 16)) {
        fail("SYNTAX");
    }
    return raw;
}

std::string decode_word(const std::string &raw) {
    if (!charset_ok(raw, WORD_CHARS, 1, 16)) {
        fail("SYNTAX");
    }
    return raw;
}

Kind decode_kind(const std::string &raw) {
    Kind kind = Kind::Star;
    if (dom::parse_kind(raw, kind) != Status::Ok) {
        fail("ARG");
    }
    return kind;
}

std::map<std::string, std::string> parse_pairs(const std::vector<std::string> &tokens,
                                               const std::vector<std::string> &allowed) {
    std::map<std::string, std::string> found;
    for (std::size_t i = 0; i < tokens.size(); ++i) {
        const std::string &tok = tokens[i];
        std::size_t at = tok.find('=');
        if (at == std::string::npos || at == 0 || at + 1 == tok.size()) {
            fail("SYNTAX");
        }
        std::string key = tok.substr(0, at);
        std::string value = tok.substr(at + 1);
        bool known = false;
        for (std::size_t k = 0; k < allowed.size(); ++k) {
            if (allowed[k] == key) {
                known = true;
                break;
            }
        }
        if (!known || found.count(key) != 0) {
            fail("SYNTAX");
        }
        found[key] = value;
    }
    return found;
}

void require_keys(const std::map<std::string, std::string> &pairs,
                  const std::vector<std::string> &keys) {
    for (std::size_t i = 0; i < keys.size(); ++i) {
        if (pairs.count(keys[i]) == 0) {
            fail("ARG");
        }
    }
}

}  // namespace lex
}  // namespace engine
