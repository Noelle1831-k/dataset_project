#include "common.h"

static bool lex_is_space(char ch) {
    return isspace((unsigned char)ch) != 0;
}

bool lex_has_extra(const Command *cmd, const char *const *allowed, int count) {
    for (int i = 0; i < cmd->field_count; i++) {
        bool known = false;
        for (int j = 0; j < count; j++) {
            if (strcmp(cmd->fields[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return true;
        }
    }
    return false;
}

const char *lex_field(const Command *cmd, const char *key) {
    for (int i = 0; i < cmd->field_count; i++) {
        if (strcmp(cmd->fields[i].key, key) == 0) {
            return cmd->fields[i].value;
        }
    }
    return NULL;
}

int lex_parse(const char *line, Command *cmd) {
    cmd->field_count = 0;
    cmd->command[0] = '\0';
    const char *p = line;
    while (*p && lex_is_space(*p)) {
        p++;
    }
    if (!*p) {
        return 0;
    }
    size_t len = 0;
    while (*p && !lex_is_space(*p)) {
        char ch = (char)toupper((unsigned char)*p);
        if (!isalpha((unsigned char)ch) || len + 1 >= sizeof(cmd->command)) {
            return -1;
        }
        cmd->command[len++] = ch;
        p++;
    }
    cmd->command[len] = '\0';
    while (*p) {
        while (*p && lex_is_space(*p)) {
            p++;
        }
        if (!*p) {
            break;
        }
        char token[160];
        size_t tlen = 0;
        while (*p && !lex_is_space(*p)) {
            if (tlen + 1 >= sizeof(token)) {
                return -1;
            }
            token[tlen++] = *p++;
        }
        token[tlen] = '\0';
        char *eq = strchr(token, '=');
        if (eq == NULL || strchr(eq + 1, '=') != NULL || eq == token || eq[1] == '\0') {
            return -1;
        }
        if (cmd->field_count >= MAX_FIELDS) {
            return -1;
        }
        Field *slot = &cmd->fields[cmd->field_count];
        size_t klen = (size_t)(eq - token);
        if (klen >= sizeof(slot->key)) {
            return -1;
        }
        for (size_t i = 0; i < klen; i++) {
            slot->key[i] = (char)tolower((unsigned char)token[i]);
        }
        slot->key[klen] = '\0';
        size_t vlen = strlen(eq + 1);
        if (vlen >= sizeof(slot->value)) {
            return -1;
        }
        memcpy(slot->value, eq + 1, vlen + 1);
        for (int i = 0; i < cmd->field_count; i++) {
            if (strcmp(cmd->fields[i].key, slot->key) == 0) {
                return -1;
            }
        }
        cmd->field_count++;
    }
    return 1;
}

bool lex_decode_int(const char *raw, int64_t *out) {
    if (raw == NULL) {
        return false;
    }
    size_t len = strlen(raw);
    if (len == 0 || len > 9) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        start = 1;
    }
    if (start >= len) {
        return false;
    }
    int64_t value = 0;
    for (size_t i = start; i < len; i++) {
        if (!isdigit((unsigned char)raw[i])) {
            return false;
        }
        value = value * 10 + (raw[i] - '0');
    }
    *out = negative ? -value : value;
    return true;
}

bool lex_in_range(int64_t value, int64_t low, int64_t high) {
    return value >= low && value <= high;
}

bool lex_decode_word(const char *raw, size_t limit, char *out, size_t out_size) {
    if (raw == NULL) {
        return false;
    }
    size_t len = strlen(raw);
    if (len == 0 || len > limit || len + 1 > out_size) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        char ch = raw[i];
        bool plain = isalnum((unsigned char)ch) != 0;
        bool dotted = ch == '_' || ch == '.' || ch == ':' || ch == '-';
        if (!plain && !dotted) {
            return false;
        }
    }
    memcpy(out, raw, len + 1);
    return true;
}

bool lex_decode_upper(const char *raw, const char *const *choices, int count, char *out, size_t out_size) {
    if (raw == NULL) {
        return false;
    }
    size_t len = strlen(raw);
    if (len == 0 || len > 8 || len + 1 > out_size) {
        return false;
    }
    char local[9];
    for (size_t i = 0; i < len; i++) {
        local[i] = (char)toupper((unsigned char)raw[i]);
    }
    local[len] = '\0';
    for (int i = 0; i < count; i++) {
        if (strcmp(choices[i], local) == 0) {
            memcpy(out, local, len + 1);
            return true;
        }
    }
    return false;
}
