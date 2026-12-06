#include "app.hpp"

Rows splitFields(const std::string &line) {
    Rows fields;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        fields.push_back(token);
    }
    return fields;
}

bool parseIntStrict(const std::string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    try {
        value = std::stoll(text);
    } catch (const std::exception &) {
        return false;
    }
    return true;
}

bool parseNonneg(const std::string &text, long long &value) {
    long long parsed = 0;
    if (!parseIntStrict(text, parsed)) {
        return false;
    }
    if (parsed < 0) {
        return false;
    }
    value = parsed;
    return true;
}

bool validId(const std::string &text) {
    if (text.empty() || text.size() > static_cast<size_t>(MAX_ID)) {
        return false;
    }
    char first = text[0];
    if (!((first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z'))) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

std::string normalizeWord(const std::string &token) {
    std::string out;
    for (size_t i = 0; i < token.size(); ++i) {
        char ch = token[i];
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch + 32);
        }
        if ((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '\'') {
            out.push_back(ch);
        }
    }
    return out;
}

std::vector<std::vector<std::string>> parseLyrics(const std::string &text) {
    std::vector<std::vector<std::string>> result;
    size_t start = 0;
    while (start <= text.size()) {
        size_t slash = text.find(LINE_SEP, start);
        std::string segment = text.substr(start, slash == std::string::npos ? std::string::npos : slash - start);
        std::vector<std::string> words;
        size_t pos = 0;
        while (pos <= segment.size()) {
            size_t sep = segment.find(WORD_SEP, pos);
            std::string token = segment.substr(pos, sep == std::string::npos ? std::string::npos : sep - pos);
            std::string word = normalizeWord(token);
            if (!word.empty()) {
                words.push_back(word);
            }
            if (sep == std::string::npos) {
                break;
            }
            pos = sep + 1;
        }
        if (!words.empty()) {
            result.push_back(words);
        }
        if (slash == std::string::npos) {
            break;
        }
        start = slash + 1;
    }
    return result;
}
