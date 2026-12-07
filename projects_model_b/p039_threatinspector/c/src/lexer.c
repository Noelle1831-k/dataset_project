#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_SYNTAX: return "SYNTAX";
        case ST_ARGS: return "ARGS";
        case ST_ID: return "ID";
        case ST_NAME: return "NAME";
        case ST_KIND: return "KIND";
        case ST_SCORE: return "SCORE";
        case ST_VERDICT: return "VERDICT";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_RANGE: return "RANGE";
        case ST_CAPACITY: return "CAPACITY";
        case ST_UNKNOWN: return "UNKNOWN";
        case ST_INTERNAL: return "INTERNAL";
    }
    return "INTERNAL";
}

static void copy_text(char *dest, size_t cap, const char *source) {
    if (cap == 0) return;
    strncpy(dest, source, cap - 1);
    dest[cap - 1] = '\0';
}

static bool key_equal(const char *left, const char *right) {
    return strcmp(left, right) == 0;
}

StatusCode lex_decode_int(const char *raw, int64_t *value) {
    const char *body = raw;
    if (*body == '-') body += 1;
    if (*body == '\0' || strlen(body) > 8) return ST_SYNTAX;
    for (const char *cursor = body; *cursor != '\0'; cursor += 1) {
        if (!isdigit((unsigned char)*cursor)) return ST_SYNTAX;
    }
    const int64_t parsed = strtoll(raw, NULL, 10);
    if (parsed > MAX_SAFE_NUMBER || parsed < -MAX_SAFE_NUMBER) return ST_SCORE;
    *value = parsed;
    return ST_OK;
}

StatusCode lex_parse_line(const char *line, ParsedLine *out) {
    memset(out, 0, sizeof(*out));
    char buffer[2048];
    copy_text(buffer, sizeof(buffer), line);
    char *tokens[MAX_TOKENS + 1];
    int count = 0;
    char *token = strtok(buffer, " \t\r\n");
    while (token != NULL) {
        if (count > MAX_TOKENS) return ST_SYNTAX;
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    if (count == 0) {
        out->blank = true;
        return ST_OK;
    }
    if (count > MAX_TOKENS || strlen(tokens[0]) >= sizeof(out->command)) {
        return ST_SYNTAX;
    }
    out->blank = false;
    copy_text(out->command, sizeof(out->command), tokens[0]);
    for (char *ch = out->command; *ch != '\0'; ch += 1) {
        *ch = (char)toupper((unsigned char)*ch);
    }
    for (int i = 1; i < count; i += 1) {
        char *item = tokens[i];
        char *split = strchr(item, '=');
        if (split == NULL || strchr(split + 1, '=') != NULL) return ST_SYNTAX;
        if (split == item || split[1] == '\0') return ST_SYNTAX;
        if ((size_t)(split - item) >= sizeof(out->args[0].key)
                || strlen(split + 1) >= sizeof(out->args[0].value)) {
            return ST_SYNTAX;
        }
        char key[16];
        copy_text(key, sizeof(key), item);
        key[split - item] = '\0';
        for (char *ch = key; *ch != '\0'; ch += 1) {
            *ch = (char)tolower((unsigned char)*ch);
        }
        for (int j = 0; j < out->argc; j += 1) {
            if (key_equal(out->args[j].key, key)) return ST_SYNTAX;
        }
        if (out->argc >= MAX_ARGS) return ST_SYNTAX;
        copy_text(out->args[out->argc].key, sizeof(out->args[0].key), key);
        copy_text(out->args[out->argc].value, sizeof(out->args[0].value),
                  split + 1);
        out->argc += 1;
    }
    return ST_OK;
}

StatusCode lex_require_keys(const ParsedLine *parsed,
                            const char *const allowed[],
                            const char *const required[]) {
    for (int i = 0; i < parsed->argc; i += 1) {
        bool found = false;
        for (int j = 0; allowed[j] != NULL; j += 1) {
            if (key_equal(parsed->args[i].key, allowed[j])) found = true;
        }
        if (!found) return ST_SYNTAX;
    }
    for (int i = 0; required[i] != NULL; i += 1) {
        bool found = false;
        for (int j = 0; j < parsed->argc; j += 1) {
            if (key_equal(parsed->args[j].key, required[i])) found = true;
        }
        if (!found) return ST_ARGS;
    }
    return ST_OK;
}

StatusCode lex_optional_int(const ParsedLine *parsed, const char *key,
                            int64_t fallback, int64_t *value) {
    for (int i = 0; i < parsed->argc; i += 1) {
        if (key_equal(parsed->args[i].key, key)) {
            return lex_decode_int(parsed->args[i].value, value);
        }
    }
    *value = fallback;
    return ST_OK;
}

StatusCode lex_enforce_arity(const char *command, const ParsedLine *parsed) {
    if ((strcmp(command, "REPORT") == 0 || strcmp(command, "EXIT") == 0
            || strcmp(command, "QUIT") == 0) && parsed->argc > 0) {
        return ST_SYNTAX;
    }
    return ST_OK;
}
