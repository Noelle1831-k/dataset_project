#include "app.hpp"

#include <cctype>

const char *LANGS[] = {"py", "js", "cpp", "c", "go", "rs", "java", "sh"};
const int LANG_COUNT = 8;

static bool is_space_char(char ch) {
    return std::isspace(static_cast<unsigned char>(ch)) != 0;
}

static std::string trim_text(const std::string &text) {
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end && is_space_char(text[begin])) {
        begin += 1;
    }
    while (end > begin && is_space_char(text[end - 1])) {
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> out;
    size_t idx = 0;
    while (idx < line.size()) {
        while (idx < line.size() && is_space_char(line[idx])) {
            idx += 1;
        }
        if (idx >= line.size()) {
            break;
        }
        size_t start = idx;
        while (idx < line.size() && !is_space_char(line[idx])) {
            idx += 1;
        }
        out.push_back(line.substr(start, idx - start));
    }
    return out;
}

void take_fields(const std::string &line, int count,
                 std::vector<std::string> &head, std::string &rest) {
    size_t idx = 0;
    head.clear();
    while (static_cast<int>(head.size()) < count) {
        while (idx < line.size() && is_space_char(line[idx])) {
            idx += 1;
        }
        if (idx >= line.size()) {
            break;
        }
        size_t start = idx;
        while (idx < line.size() && !is_space_char(line[idx])) {
            idx += 1;
        }
        head.push_back(line.substr(start, idx - start));
    }
    if (idx < line.size()) {
        rest = trim_text(line.substr(idx));
    } else {
        rest = "";
    }
}

bool parse_int(const std::string &text, int low, int high, int &out) {
    std::string body = trim_text(text);
    if (body.empty()) {
        return false;
    }
    if (body[0] == '+') {
        body = body.substr(1);
    } else if (body[0] == '-') {
        return false;
    }
    if (body.empty() || body.size() > 9) {
        return false;
    }
    for (size_t i = 0; i < body.size(); i += 1) {
        if (std::isdigit(static_cast<unsigned char>(body[i])) == 0) {
            return false;
        }
    }
    long value = std::strtol(body.c_str(), NULL, 10);
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    for (size_t i = 1; i < text.size(); i += 1) {
        char ch = text[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9');
        if (!ok && ch != '-' && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_lang(const std::string &text) {
    for (int i = 0; i < LANG_COUNT; i += 1) {
        if (text == LANGS[i]) {
            return true;
        }
    }
    return false;
}

bool parse_tags(const std::string &text, std::vector<std::string> &out) {
    out.clear();
    if (text == "-") {
        return true;
    }
    if (text.empty()) {
        return false;
    }
    std::vector<std::string> raw;
    size_t start = 0;
    while (true) {
        size_t next = text.find(',', start);
        if (next == std::string::npos) {
            raw.push_back(text.substr(start));
            break;
        }
        raw.push_back(text.substr(start, next - start));
        start = next + 1;
    }
    if (raw.size() > 8) {
        return false;
    }
    for (size_t i = 0; i < raw.size(); i += 1) {
        const std::string &item = raw[i];
        if (item.empty() || item.size() > 12) {
            return false;
        }
        for (size_t j = 0; j < item.size(); j += 1) {
            char ch = item[j];
            bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9');
            if (!ok && ch != '-' && ch != '_') {
                return false;
            }
        }
        for (size_t j = 0; j < out.size(); j += 1) {
            if (out[j] == item) {
                return false;
            }
        }
        out.push_back(item);
    }
    return true;
}

bool valid_title(const std::string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!ok) {
            ok = (ch >= '0' && ch <= '9') || ch == '-' || ch == '_';
        }
        if (!ok) {
            return false;
        }
    }
    return true;
}

std::string render_title(const std::string &text) {
    std::string out = text;
    for (size_t i = 0; i < out.size(); i += 1) {
        if (out[i] == '_') {
            out[i] = ' ';
        }
    }
    return out;
}

bool decode_body(const std::string &text, std::vector<std::string> &out) {
    out.clear();
    if (text.empty() || text.size() > 400) {
        return false;
    }
    size_t start = 0;
    while (true) {
        size_t next = text.find('~', start);
        std::string line;
        if (next == std::string::npos) {
            line = text.substr(start);
        } else {
            line = text.substr(start, next - start);
        }
        if (line.size() > 120) {
            return false;
        }
        for (size_t i = 0; i < line.size(); i += 1) {
            int code = static_cast<int>(line[i]);
            if ((code < 32 && code != 9) || code > 126) {
                return false;
            }
        }
        out.push_back(line);
        if (next == std::string::npos) {
            break;
        }
        start = next + 1;
    }
    if (out.size() > 40) {
        out.clear();
        return false;
    }
    return true;
}
