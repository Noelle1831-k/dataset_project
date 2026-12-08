#include "common.h"

static ParsedLine blank_line(void) {
    ParsedLine out;
    memset(&out, 0, sizeof(out));
    out.kind = LINE_BLANK;
    return out;
}

static ParsedLine bad_line(void) {
    ParsedLine out;
    memset(&out, 0, sizeof(out));
    out.kind = LINE_ERROR;
    return out;
}

ParsedLine lex_parse(const char *line) {
    const char *begin = line;
    const char *end = line + strlen(line);
    while (begin < end && isspace((unsigned char)*begin)) begin++;
    while (end > begin && isspace((unsigned char)*(end - 1))) end--;
    if (begin == end) return blank_line();
    if ((size_t)(end - begin) > LINE_MAX_LEN) return bad_line();
    ParsedLine out;
    memset(&out, 0, sizeof(out));
    out.kind = LINE_TOKEN;
    const char *cursor = begin;
    while (cursor < end && !isspace((unsigned char)*cursor)) cursor++;
    size_t command_len = (size_t)(cursor - begin);
    if (command_len == 0 || command_len >= sizeof(out.token.command)) return bad_line();
    for (size_t i = 0; i < command_len; i++) {
        out.token.command[i] = (char)toupper((unsigned char)begin[i]);
    }
    out.token.command[command_len] = '\0';
    while (cursor < end) {
        while (cursor < end && isspace((unsigned char)*cursor)) cursor++;
        if (cursor == end) break;
        const char *start = cursor;
        while (cursor < end && !isspace((unsigned char)*cursor)) cursor++;
        size_t item_len = (size_t)(cursor - start);
        const char *eq = memchr(start, '=', item_len);
        if (eq == NULL || eq == start || eq == start + item_len - 1) return bad_line();
        if (memchr(eq + 1, '=', (size_t)(start + item_len - eq - 1)) != NULL) return bad_line();
        size_t key_len = (size_t)(eq - start);
        if (key_len >= KEY_MAX || out.token.nkeys >= KEYS_MAX) return bad_line();
        for (size_t i = 0; i < key_len; i++) {
            unsigned char ch = (unsigned char)start[i];
            unsigned char low = (unsigned char)tolower(ch);
            if (!islower(low) && !isdigit(low) && low != '_') return bad_line();
            out.token.keys[out.token.nkeys][i] = (char)low;
        }
        out.token.keys[out.token.nkeys][key_len] = '\0';
        for (int j = 0; j < out.token.nkeys; j++) {
            if (strcmp(out.token.keys[j], out.token.keys[out.token.nkeys]) == 0) return bad_line();
        }
        size_t value_len = item_len - key_len - 1;
        if (value_len >= VALUE_MAX) return bad_line();
        memcpy(out.token.values[out.token.nkeys], eq + 1, value_len);
        out.token.values[out.token.nkeys][value_len] = '\0';
        out.token.nkeys++;
    }
    return out;
}

bool lex_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL) return false;
    size_t len = strlen(text);
    if (len == 0 || len > 12) return false;
    size_t at = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        at = 1;
    }
    if (at == len) return false;
    int64_t number = 0;
    for (size_t i = at; i < len; i++) {
        if (!isdigit((unsigned char)text[i])) return false;
        number = number * 10 + (text[i] - '0');
        if (number > 1000000000000LL) return false;
    }
    if (negative) number = -number;
    if (number < low || number > high) return false;
    *out = number;
    return true;
}

bool lex_id(const char *text) {
    if (text == NULL) return false;
    size_t len = strlen(text);
    if (len < 8 || len > 32) return false;
    for (size_t i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (!islower(ch) && !isdigit(ch) && ch != '_') return false;
    }
    return true;
}

bool lex_task(const char *text) {
    if (text == NULL) return false;
    size_t len = strlen(text);
    if (len < 1 || len > 24) return false;
    for (size_t i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (!islower(ch) && !isdigit(ch) && ch != '_') return false;
    }
    return true;
}

bool lex_role(const char *text) {
    return text != NULL && (strcmp(text, "engineer") == 0 ||
        strcmp(text, "sales") == 0 || strcmp(text, "support") == 0);
}

const char *lex_get(const Token *token, const char *key) {
    for (int i = 0; i < token->nkeys; i++) {
        if (strcmp(token->keys[i], key) == 0) return token->values[i];
    }
    return NULL;
}

bool lex_has(const Token *token, const char *key) { return lex_get(token, key) != NULL; }

bool lex_only_keys(const Token *token, const char *const *allowed, int count) {
    for (int i = 0; i < token->nkeys; i++) {
        bool found = false;
        for (int j = 0; j < count; j++) {
            if (strcmp(token->keys[i], allowed[j]) == 0) found = true;
        }
        if (!found) return false;
    }
    return true;
}

bool lex_require_keys(const Token *token, const char *const *required, int count) {
    for (int i = 0; i < count; i++) {
        if (!lex_has(token, required[i])) return false;
    }
    return true;
}
