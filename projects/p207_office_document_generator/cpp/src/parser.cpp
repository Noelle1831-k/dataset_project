#include "app.hpp"

namespace parser {

const char *ERR_SYNTAX = "SYNTAX";
const char *ERR_ID = "ID";
const char *ERR_TYPE = "TYPE";
const char *ERR_ARG = "ARG";
const char *ERR_DUP = "DUP";
const char *ERR_NOENT = "NOENT";
const char *ERR_LIMIT = "LIMIT";
const char *ERR_STATE = "STATE";

static bool isSpace(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

bool tokenize(const std::string &line, std::vector<std::string> &tokens) {
    tokens.clear();
    std::string current;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (isSpace(ch)) {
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
    return !tokens.empty();
}

bool parseUnits(const std::string &text, int low, int high, int &value) {
    if (text.empty() || text.size() > 5) {
        return false;
    }
    int total = 0;
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
    }
    if (total < low || total > high) {
        return false;
    }
    value = total;
    return true;
}

bool validId(const std::string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= '0' && ch <= '9');
        if (!alnum && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool validTitle(const std::string &text) {
    if (text.size() < 1 || text.size() > 24) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        int code = static_cast<int>(static_cast<unsigned char>(text[i]));
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

bool validType(const std::string &text) {
    return text == "LETTER" || text == "MEMO" || text == "REPORT" || text == "SLIDES";
}

bool validKind(const std::string &text) {
    return text == "TEXT" || text == "TABLE" || text == "IMAGE";
}

bool validStyle(const std::string &text) {
    return text == "COMPACT" || text == "NORMAL" || text == "WIDE";
}

std::string commandOf(const std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return "";
    }
    const std::string &verb = tokens[0];
    if (verb == "DOC" || verb == "ADD" || verb == "EDIT" || verb == "DEL" ||
        verb == "LAYOUT" || verb == "PAGE" || verb == "RANK" || verb == "STATS" ||
        verb == "UNDO") {
        return verb;
    }
    return "";
}

}
