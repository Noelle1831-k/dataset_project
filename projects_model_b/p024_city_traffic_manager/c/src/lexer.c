#include "common.h"
#include <stdarg.h>

static char g_error[16] = "";

void err_set(const char *code) {
    snprintf(g_error, sizeof(g_error), "%s", code);
}

const char *err_get(void) { return g_error; }
void err_clear(void) { g_error[0] = '\0'; }
bool err_any(void) { return g_error[0] != '\0'; }

void out_reset(Output *out) { out->count = 0; }

void out_add(Output *out, const char *text) {
    if (out->count >= MAX_OUTPUT) return;
    snprintf(out->lines[out->count], MAX_LINE, "%s", text);
    out->count += 1;
}

void out_addf(Output *out, const char *fmt, ...) {
    va_list args;
    if (out->count >= MAX_OUTPUT) return;
    va_start(args, fmt);
    vsnprintf(out->lines[out->count], MAX_LINE, fmt, args);
    va_end(args);
    out->count += 1;
}

static const Field *lex_field(const Command *cmd, const char *key) {
    int i;
    for (i = 0; i < cmd->field_count; ++i) {
        if (strcmp(cmd->fields[i].key, key) == 0) return &cmd->fields[i];
    }
    return NULL;
}

int lex_parse(const char *line, Command *cmd) {
    char work[2048];
    char *token;
    memset(cmd, 0, sizeof(*cmd));
    strncpy(work, line, sizeof(work) - 1);
    work[sizeof(work) - 1] = '\0';
    token = strtok(work, " \t\r\n");
    if (token == NULL) {
        err_set("SYNTAX");
        return 0;
    }
    if (strlen(token) >= sizeof(cmd->verb)) {
        err_set("SYNTAX");
        return 0;
    }
    strcpy(cmd->verb, token);
    for (size_t i = 0; cmd->verb[i] != '\0'; ++i) {
        if (!isalpha((unsigned char)cmd->verb[i])) {
            err_set("SYNTAX");
            return 0;
        }
        cmd->verb[i] = (char)toupper((unsigned char)cmd->verb[i]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *at = strchr(token, '=');
        const Field *existing;
        Field *slot;
        if (at == NULL || at == token || at[1] == '\0') {
            err_set("SYNTAX");
            return 0;
        }
        if (cmd->field_count >= MAX_FIELDS || strlen(at + 1) >= 64 ||
            (size_t)(at - token) >= 16) {
            err_set("ARG");
            return 0;
        }
        for (char *ch = token; ch < at; ++ch) {
            if (!isalpha((unsigned char)*ch)) {
                err_set("SYNTAX");
                return 0;
            }
            *ch = (char)tolower((unsigned char)*ch);
        }
        slot = &cmd->fields[cmd->field_count];
        memcpy(slot->key, token, (size_t)(at - token));
        slot->key[at - token] = '\0';
        existing = lex_field(cmd, slot->key);
        if (existing != NULL) {
            err_set("ARG");
            return 0;
        }
        strncpy(slot->value, at + 1, 63);
        cmd->field_count += 1;
    }
    return 1;
}

int lex_uint(const char *text, int64_t maximum, int64_t *value) {
    int64_t parsed;
    if (text == NULL || text[0] == '\0') {
        err_set("ARG");
        return 0;
    }
    for (size_t i = 0; text[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)text[i])) {
            err_set("ARG");
            return 0;
        }
    }
    parsed = strtoll(text, NULL, 10);
    if (parsed < 0 || parsed > maximum) {
        err_set("ARG");
        return 0;
    }
    *value = parsed;
    return 1;
}

int lex_id(const char *text, char *result) {
    size_t length = text == NULL ? 0 : strlen(text);
    if (length < 1 || length > 16) {
        err_set("ARG");
        return 0;
    }
    for (size_t i = 0; i < length; ++i) {
        if (!isalnum((unsigned char)text[i]) && text[i] != '_' && text[i] != '-') {
            err_set("ARG");
            return 0;
        }
    }
    strcpy(result, text);
    return 1;
}

const char *lex_require(const Command *cmd, const char *key) {
    const Field *field = lex_field(cmd, key);
    if (field == NULL) {
        err_set("ARG");
        return NULL;
    }
    return field->value;
}

int lex_has(const Command *cmd, const char *key) {
    return lex_field(cmd, key) != NULL;
}

int lex_key_is(const Command *cmd, const char *key) {
    return lex_has(cmd, key);
}

int lex_reject(const Command *cmd, const char *allowed[], int count) {
    int i;
    int j;
    for (i = 0; i < cmd->field_count; ++i) {
        bool found = false;
        for (j = 0; j < count; ++j) {
            if (strcmp(cmd->fields[i].key, allowed[j]) == 0) found = true;
        }
        if (!found) {
            err_set("ARG");
            return 0;
        }
    }
    return 1;
}
