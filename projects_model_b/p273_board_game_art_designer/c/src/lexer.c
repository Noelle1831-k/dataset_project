#include "common.h"

static void copy_text(char *dst, size_t size, const char *src) {
    size_t len = strlen(src);
    if (len >= size) len = size - 1;
    memcpy(dst, src, len);
    dst[len] = '\0';
}

void lex_upper(const char *raw, char *out, size_t size) {
    size_t i = 0;
    if (size == 0) return;
    for (; raw[i] != '\0' && i + 1 < size; ++i) {
        out[i] = (char)toupper((unsigned char)raw[i]);
    }
    out[i] = '\0';
}

bool lex_normalize_id(const char *raw, char *out, size_t size) {
    if (raw == NULL || size < 2) return false;
    lex_upper(raw, out, size);
    if (out[0] == '\0' || strlen(out) > 16) return false;
    for (const char *p = out; *p != '\0'; ++p) {
        if (!isalnum((unsigned char)*p) && *p != '_') return false;
    }
    return true;
}

bool lex_decode_int(const char *raw, int64_t *value) {
    if (raw == NULL || raw[0] == '\0') return false;
    size_t pos = (raw[0] == '-') ? 1 : 0;
    if (raw[pos] == '\0') return false;
    int64_t number = 0;
    for (; raw[pos] != '\0'; ++pos) {
        if (raw[pos] < '0' || raw[pos] > '9') return false;
        int digit = raw[pos] - '0';
        if (number > (INT64_MAX - digit) / 10) return false;
        number = number * 10 + digit;
    }
    *value = raw[0] == '-' ? -number : number;
    return true;
}

const char *lex_field(const Fields *fields, const char *key) {
    for (size_t i = 0; i < fields->count; ++i) {
        if (strcmp(fields->items[i].key, key) == 0) return fields->items[i].value;
    }
    return NULL;
}

const char *lex_code_name(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_CONFLICT: return "CONFLICT";
        case ST_STATE: return "STATE";
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN: return "UNKNOWN_COMMAND";
        default: return "OK";
    }
}

Parsed lex_parse_line(const char *line) {
    Parsed parsed;
    memset(&parsed, 0, sizeof(parsed));
    char text[513];
    copy_text(text, sizeof(text), line);
    size_t length = strlen(text);
    while (length > 0 && isspace((unsigned char)text[length - 1])) text[--length] = '\0';
    size_t start = 0;
    while (text[start] != '\0' && isspace((unsigned char)text[start])) ++start;
    if (text[start] == '\0' || length - start > 512) return parsed;
    char *cursor = text + start;
    size_t tokens = 0;
    while (*cursor != '\0') {
        while (isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor == '\0') break;
        if (++tokens > FIELD_MAX) return parsed;
        char *end = cursor;
        while (*end != '\0' && !isspace((unsigned char)*end)) ++end;
        char token[64];
        size_t tlen = (size_t)(end - cursor);
        if (tlen >= sizeof(token)) return parsed;
        memcpy(token, cursor, tlen);
        token[tlen] = '\0';
        if (tokens == 1) {
            lex_upper(token, parsed.command, sizeof(parsed.command));
        } else {
            char *eq = strchr(token, '=');
            if (eq == NULL || eq == token || eq[1] == '\0' || strchr(eq + 1, '=') != NULL) return parsed;
            char key[20];
            size_t klen = (size_t)(eq - token);
            if (klen >= sizeof(key)) return parsed;
            for (size_t i = 0; i < klen; ++i) key[i] = (char)tolower((unsigned char)token[i]);
            key[klen] = '\0';
            if (lex_field(&parsed.fields, key) != NULL) return parsed;
            if (strlen(eq + 1) >= sizeof(parsed.fields.items[0].value)) return parsed;
            copy_text(parsed.fields.items[parsed.fields.count].key, 20, key);
            copy_text(parsed.fields.items[parsed.fields.count].value, 40, eq + 1);
            parsed.fields.count += 1;
        }
        cursor = end;
    }
    parsed.ok = parsed.command[0] != '\0';
    return parsed;
}
