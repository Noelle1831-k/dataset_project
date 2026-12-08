#include "common.h"

void err_set(Error *err, const char *code, const char *detail) {
    if (err == NULL) return;
    snprintf(err->code, sizeof(err->code), "%s", code);
    snprintf(err->detail, sizeof(err->detail), "%s", detail == NULL ? "" : detail);
}

void lex_format_error(const Error *err, char *out, size_t cap) {
    const char *code = err->code;
    if (strcmp(code, "DUP_KEY") == 0 || strcmp(code, "UNKNOWN_KEY") == 0 ||
        strcmp(code, "MISSING") == 0 || strcmp(code, "BAD_TYPE") == 0) {
        snprintf(out, cap, "ERR %s key=%s", code, err->detail);
    } else if (strcmp(code, "EXISTS") == 0 || strcmp(code, "NOT_FOUND") == 0) {
        snprintf(out, cap, "ERR %s id=%s", code, err->detail);
    } else if (strcmp(code, "BAD_ARG") == 0) {
        snprintf(out, cap, "ERR BAD_ARG field=%s", err->detail);
    } else if (strcmp(code, "RANGE") == 0) {
        snprintf(out, cap, "ERR RANGE %s", err->detail);
    } else {
        snprintf(out, cap, "ERR %s", code);
    }
}

const char *lex_arg(const LexLine *line, const char *key) {
    for (int index = 0; index < line->arg_count; ++index) {
        if (strcmp(line->args[index].key, key) == 0) return line->args[index].value;
    }
    return NULL;
}

bool lex_has(const LexLine *line, const char *key) { return lex_arg(line, key) != NULL; }

static bool lex_key_valid(const char *key) {
    if (*key == '\0') return false;
    for (const char *cursor = key; *cursor != '\0'; ++cursor) {
        char ch = *cursor;
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) return false;
    }
    return true;
}

bool lex_parse_line(const char *raw, LexLine *line, Error *err) {
    char work[MAX_LINE_LEN];
    size_t length = strlen(raw);
    if (length >= sizeof(work)) {
        err_set(err, "SYNTAX", "");
        return false;
    }
    memcpy(work, raw, length + 1);
    char *start = work;
    while (*start != '\0' && isspace((unsigned char)*start)) ++start;
    char *end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) --end;
    *end = '\0';
    line->present = false;
    line->arg_count = 0;
    line->command[0] = '\0';
    if (*start == '\0') return true;
    line->present = true;
    char *head = strtok(start, " \t\r\n\v\f");
    if (head == NULL || strlen(head) >= MAX_COMMAND_LEN) {
        err_set(err, "SYNTAX", "");
        return false;
    }
    for (char *cursor = head; *cursor != '\0'; ++cursor) {
        if (*cursor >= 'a' && *cursor <= 'z') *cursor = (char)(*cursor - 'a' + 'A');
        if (*cursor < 'A' || *cursor > 'Z') {
            err_set(err, "SYNTAX", "");
            return false;
        }
    }
    strcpy(line->command, head);
    char *token = NULL;
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        if (line->arg_count >= MAX_ARGS) {
            err_set(err, "SYNTAX", "");
            return false;
        }
        char *equal = strchr(token, '=');
        if (equal == NULL || equal == token || equal[1] == '\0') {
            err_set(err, "SYNTAX", "");
            return false;
        }
        *equal = '\0';
        char *key = token;
        char *value = equal + 1;
        if (strlen(key) >= MAX_KEY_LEN || strlen(value) >= MAX_VALUE_LEN) {
            err_set(err, "SYNTAX", "");
            return false;
        }
        for (char *cursor = key; *cursor != '\0'; ++cursor) {
            if (*cursor >= 'A' && *cursor <= 'Z') *cursor = (char)(*cursor - 'A' + 'a');
        }
        if (!lex_key_valid(key)) {
            err_set(err, "SYNTAX", "");
            return false;
        }
        if (lex_has(line, key)) {
            err_set(err, "DUP_KEY", key);
            return false;
        }
        Arg *slot = &line->args[line->arg_count++];
        strcpy(slot->key, key);
        strcpy(slot->value, value);
    }
    return true;
}

bool lex_ensure_allowed(const LexLine *line, const char *const *allowed, size_t count, Error *err) {
    for (int index = 0; index < line->arg_count; ++index) {
        bool known = false;
        for (size_t slot = 0; slot < count; ++slot) {
            if (strcmp(line->args[index].key, allowed[slot]) == 0) known = true;
        }
        if (!known) {
            err_set(err, "UNKNOWN_KEY", line->args[index].key);
            return false;
        }
    }
    return true;
}

bool lex_ensure_required(const LexLine *line, const char *const *required, size_t count, Error *err) {
    for (size_t slot = 0; slot < count; ++slot) {
        if (!lex_has(line, required[slot])) {
            err_set(err, "MISSING", required[slot]);
            return false;
        }
    }
    return true;
}

static bool lex_integer_text(const char *raw) {
    const char *body = raw;
    if (*body == '-') ++body;
    size_t length = strlen(body);
    if (length == 0 || length > 12) return false;
    for (const char *cursor = body; *cursor != '\0'; ++cursor) {
        if (*cursor < '0' || *cursor > '9') return false;
    }
    return true;
}

bool lex_decode_int(const LexLine *line, const char *key, bool required, int64_t fallback,
                    int64_t *out, Error *err) {
    const char *raw = lex_arg(line, key);
    if (raw == NULL) {
        if (required) {
            err_set(err, "MISSING", key);
            return false;
        }
        *out = fallback;
        return true;
    }
    if (!lex_integer_text(raw)) {
        err_set(err, "BAD_TYPE", key);
        return false;
    }
    *out = (int64_t)strtoll(raw, NULL, 10);
    return true;
}
