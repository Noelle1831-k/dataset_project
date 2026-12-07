#include "common.hpp"
#include <cctype>

namespace engine {

namespace {

bool is_key(const std::string &key) {
    if (key.empty() || key.size() > 16) {
        return false;
    }
    if (key[0] < 'a' || key[0] > 'z') {
        return false;
    }
    for (std::size_t i = 1; i < key.size(); ++i) {
        char c = key[i];
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_')) {
            return false;
        }
    }
    return true;
}

bool is_digit_text(const std::string &raw) {
    std::size_t pos = 0;
    if (!raw.empty() && raw[0] == '-') {
        pos = 1;
    }
    if (pos >= raw.size() || raw.size() - pos > 9) {
        return false;
    }
    for (std::size_t i = pos; i < raw.size(); ++i) {
        if (raw[i] < '0' || raw[i] > '9') {
            return false;
        }
    }
    return true;
}

std::string field_or_fail(const Fields &fields, const std::string &key) {
    auto it = fields.find(key);
    if (it == fields.end()) {
        fail("ARG");
    }
    return it->second;
}

}  // namespace

Lines tokenize(const std::string &line) {
    Lines tokens;
    std::size_t pos = 0;
    while (pos < line.size()) {
        while (pos < line.size() && std::isspace(static_cast<unsigned char>(line[pos])) != 0) {
            ++pos;
        }
        if (pos >= line.size()) {
            break;
        }
        std::size_t start = pos;
        while (pos < line.size() && std::isspace(static_cast<unsigned char>(line[pos])) == 0) {
            ++pos;
        }
        tokens.push_back(line.substr(start, pos - start));
    }
    if (tokens.empty() || tokens.size() > 16) {
        fail("SYNTAX");
    }
    for (const std::string &token : tokens) {
        if (token.size() > TOKEN_MAX) {
            fail("SYNTAX");
        }
    }
    return tokens;
}

Fields decode_kv(const Lines &tokens) {
    Fields fields;
    for (const std::string &token : tokens) {
        std::size_t eq = token.find('=');
        if (eq == std::string::npos || token.find('=', eq + 1) != std::string::npos) {
            fail("SYNTAX");
        }
        std::string key = token.substr(0, eq);
        std::string raw = token.substr(eq + 1);
        if (!is_key(key) || raw.empty()) {
            fail("SYNTAX");
        }
        if (fields.find(key) != fields.end()) {
            fail("SYNTAX");
        }
        fields[key] = raw;
    }
    return fields;
}

void allow_only(const Fields &fields, const Lines &allowed) {
    for (const auto &entry : fields) {
        if (std::find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            fail("ARG");
        }
    }
}

void require_keys(const Fields &fields, const Lines &keys) {
    for (const std::string &key : keys) {
        if (fields.find(key) == fields.end()) {
            fail("ARG");
        }
    }
}

bool has_key(const Fields &fields, const std::string &key) {
    return fields.find(key) != fields.end();
}

i64 read_int(const Fields &fields, const std::string &key, i64 low, i64 high,
             bool required, i64 fallback) {
    auto it = fields.find(key);
    if (it == fields.end()) {
        if (!required) {
            return fallback;
        }
        fail("ARG");
    }
    if (!is_digit_text(it->second)) {
        fail("ARG");
    }
    i64 value = static_cast<i64>(std::strtoll(it->second.c_str(), nullptr, 10));
    if (value < low || value > high) {
        fail("RANGE");
    }
    return value;
}

std::string read_id(const Fields &fields, const std::string &key) {
    std::string raw = field_or_fail(fields, key);
    if (raw.empty() || raw.size() > 12) {
        fail("RANGE");
    }
    for (char c : raw) {
        bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                  (c >= '0' && c <= '9') || c == '_' || c == '-';
        if (!ok) {
            fail("RANGE");
        }
    }
    return raw;
}

std::string read_code(const Fields &fields, const std::string &key) {
    std::string raw = field_or_fail(fields, key);
    if (raw.empty() || raw.size() > 7) {
        fail("RANGE");
    }
    if (!((raw[0] >= 'A' && raw[0] <= 'Z') || (raw[0] >= 'a' && raw[0] <= 'z'))) {
        fail("RANGE");
    }
    for (std::size_t i = 1; i < raw.size(); ++i) {
        char c = raw[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))) {
            fail("RANGE");
        }
    }
    return raw;
}

Mode read_mode(const Fields &fields, const std::string &key) {
    std::string raw = field_or_fail(fields, key);
    for (int index = 0; index < MODE_COUNT; ++index) {
        Mode mode = static_cast<Mode>(index);
        if (raw == mode_name(mode)) {
            return mode;
        }
    }
    fail("RANGE");
}

bool optional_mode(const Fields &fields, const std::string &key, Mode &out) {
    if (!has_key(fields, key)) {
        return false;
    }
    out = read_mode(fields, key);
    return true;
}

bool optional_code(const Fields &fields, const std::string &key, std::string &out) {
    if (!has_key(fields, key)) {
        return false;
    }
    out = read_code(fields, key);
    return true;
}

}  // namespace engine
