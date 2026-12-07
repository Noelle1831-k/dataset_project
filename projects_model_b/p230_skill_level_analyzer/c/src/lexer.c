#include "common.h"

static bool key_character(char ch) {
    return isalpha((unsigned char)ch) || ch == '_';
}

bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    int64_t total = 0;
    for (const char *p = text; *p != '\0'; p++) {
        if (*p < '0' || *p > '9') {
            return false;
        }
        total = total * 10 + (*p - '0');
        if (total > high) {
            return false;
        }
    }
    if (total < low) {
        return false;
    }
    *out = total;
    return true;
}

bool lex_parse_slug(const char *text, char *out, size_t capacity) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    size_t length = strlen(text);
    if (length > 24 || length >= capacity) {
        return false;
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        char ch = text[i];
        bool valid = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9');
        if (!valid && ch != '_' && ch != '-') {
            return false;
        }
    }
    memcpy(out, text, length + 1);
    return true;
}

const char *lex_value(const LexedLine *line, const char *key) {
    for (int i = 0; i < line->count; i++) {
        if (strcmp(line->keys[i], key) == 0) {
            return line->values[i];
        }
    }
    return NULL;
}

bool lex_only_keys(const LexedLine *line, const char *const allowed[],
                   int allowed_count) {
    for (int i = 0; i < line->count; i++) {
        bool known = false;
        for (int j = 0; j < allowed_count; j++) {
            if (strcmp(line->keys[i], allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return false;
        }
    }
    return true;
}

static bool lex_add_pair(LexedLine *out, const char *token) {
    const char *equals = strchr(token, '=');
    if (equals == NULL || equals == token || equals[1] == '\0' ||
        strchr(equals + 1, '=') != NULL) {
        return false;
    }
    size_t key_length = (size_t)(equals - token);
    size_t value_length = strlen(equals + 1);
    if (key_length == 0 || key_length >= MAX_KEY || value_length >= MAX_VALUE) {
        return false;
    }
    if (out->count >= MAX_TOKENS) {
        return false;
    }
    for (size_t i = 0; i < key_length; i++) {
        char ch = (char)tolower((unsigned char)token[i]);
        if (!key_character(ch)) {
            return false;
        }
        out->keys[out->count][i] = ch;
    }
    out->keys[out->count][key_length] = '\0';
    memcpy(out->values[out->count], equals + 1, value_length + 1);
    for (int i = 0; i < out->count; i++) {
        if (strcmp(out->keys[i], out->keys[out->count]) == 0) {
            out->status = ST_BAD_ARG;
            return false;
        }
    }
    out->count += 1;
    return true;
}

bool lex_parse(const char *line, LexedLine *out) {
    out->count = 0;
    out->status = ST_OK;
    out->command[0] = '\0';
    size_t pos = 0;
    while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
        pos++;
    }
    if (line[pos] == '\0') {
        return false;
    }
    size_t start = pos;
    while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
        pos++;
    }
    size_t command_length = pos - start;
    if (command_length == 0 || command_length >= MAX_COMMAND) {
        out->status = ST_SYNTAX;
        return true;
    }
    for (size_t i = 0; i < command_length; i++) {
        char ch = (char)toupper((unsigned char)line[start + i]);
        out->command[i] = ch;
        if (!isalpha((unsigned char)ch)) {
            out->status = ST_SYNTAX;
            out->command[command_length] = '\0';
            return true;
        }
    }
    out->command[command_length] = '\0';
    while (true) {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
            pos++;
        }
        if (line[pos] == '\0') {
            break;
        }
        start = pos;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            pos++;
        }
        size_t token_length = pos - start;
        if (token_length == 0 || token_length >= MAX_TOKEN) {
            out->status = ST_SYNTAX;
            return true;
        }
        char token[MAX_TOKEN];
        memcpy(token, line + start, token_length);
        token[token_length] = '\0';
        if (!lex_add_pair(out, token)) {
            if (out->status != ST_BAD_ARG) {
                out->status = ST_SYNTAX;
            }
            return true;
        }
    }
    return true;
}

bool lex_decode_skill(const LexedLine *line, bool require_all, DecodedSkill *out) {
    static const char *allowed[] = {"skill", "attr", "complexity", "progression"};
    if (!lex_only_keys(line, allowed, 4)) {
        return false;
    }
    const char *id = lex_value(line, "skill");
    if (id == NULL || !lex_parse_slug(id, out->id, sizeof(out->id))) {
        return false;
    }
    const char *attr = lex_value(line, "attr");
    const char *complexity = lex_value(line, "complexity");
    const char *progression = lex_value(line, "progression");
    out->has_attr = false;
    out->has_complexity = false;
    out->has_progression = false;
    if (attr != NULL) {
        if (!lex_parse_int(attr, 0, 100, &out->attr)) {
            return false;
        }
        out->has_attr = true;
    }
    if (complexity != NULL) {
        if (!lex_parse_int(complexity, 1, 10, &out->complexity)) {
            return false;
        }
        out->has_complexity = true;
    }
    if (progression != NULL) {
        if (!lex_parse_int(progression, 0, 100, &out->progression)) {
            return false;
        }
        out->has_progression = true;
    }
    if (require_all && !(out->has_attr && out->has_complexity && out->has_progression)) {
        return false;
    }
    if (!require_all && !(out->has_attr || out->has_complexity || out->has_progression)) {
        return false;
    }
    return true;
}
