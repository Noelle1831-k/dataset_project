#include "common.h"

void lex_fail(CliError *err, const char *code, const char *detail) {
    err->status = ST_BAD_ARG;
    snprintf(err->code, sizeof(err->code), "%s", code);
    snprintf(err->detail, sizeof(err->detail), "%s", detail);
}

int lex_tokenize(const char *line, TokenVec *out, CliError *err) {
    size_t length = strlen(line);
    if (length >= LEX_LINE_CAP) {
        lex_fail(err, "ARGS", "line too long");
        return 0;
    }
    memcpy(out->storage, line, length + 1);
    out->count = 0;
    char *cursor = out->storage;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (out->count >= LEX_MAX_TOKENS) {
            lex_fail(err, "ARGS", "too many tokens");
            return 0;
        }
        out->items[out->count++] = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return 1;
}

int lex_parse_ident(const char *token, char *out, CliError *err) {
    size_t length = strlen(token);
    bool valid = length >= 1 && length <= DOM_ID_MAX;
    for (size_t index = 0; index < length; index++) {
        char value = token[index];
        bool legal = (value >= 'A' && value <= 'Z') ||
                     (value >= 'a' && value <= 'z') ||
                     (value >= '0' && value <= '9') ||
                     value == '_' || value == '.' || value == ':' ||
                     value == '-';
        if (!legal) {
            valid = false;
        }
    }
    if (!valid) {
        lex_fail(err, "ID", token);
        return 0;
    }
    memcpy(out, token, length + 1);
    return 1;
}

int lex_parse_unsigned(const char *token, int low, int high,
                       const char *name, int *out, CliError *err) {
    bool digits = token[0] != '\0';
    for (const char *cursor = token; *cursor != '\0'; cursor++) {
        if (*cursor < '0' || *cursor > '9') {
            digits = false;
        }
    }
    char detail[LEX_DETAIL_CAP];
    if (!digits) {
        snprintf(detail, sizeof(detail), "%s=%s", name, token);
        lex_fail(err, "ARGS", detail);
        return 0;
    }
    const char *canonical = token;
    while (*canonical == '0' && canonical[1] != '\0') {
        canonical++;
    }
    if (strlen(canonical) > 5) {
        snprintf(detail, sizeof(detail), "%s=%s", name, canonical);
        lex_fail(err, "RANGE", detail);
        return 0;
    }
    long value = strtol(canonical, NULL, 10);
    if (value < low || value > high) {
        snprintf(detail, sizeof(detail), "%s=%" PRId64, name,
                 (int64_t)value);
        lex_fail(err, "RANGE", detail);
        return 0;
    }
    *out = (int)value;
    return 1;
}

int lex_parse_deps(const char *token, char out[][DOM_ID_MAX + 1],
                   int *out_count, CliError *err) {
    if (strcmp(token, "-") == 0) {
        *out_count = 0;
        return 1;
    }
    if (strlen(token) >= LEX_LINE_CAP) {
        lex_fail(err, "ARGS", "deps too long");
        return 0;
    }
    char copy[LEX_LINE_CAP];
    memcpy(copy, token, strlen(token) + 1);
    char *cursor = copy;
    int count = 0;
    while (true) {
        char *comma = strchr(cursor, ',');
        if (comma != NULL) {
            *comma = '\0';
        }
        if (*cursor == '\0') {
            lex_fail(err, "ARGS", "deps=");
            return 0;
        }
        if (count >= DOM_MAX_DEPS) {
            lex_fail(err, "ARGS", "deps=too-many");
            return 0;
        }
        if (!lex_parse_ident(cursor, out[count], err)) {
            return 0;
        }
        for (int index = 0; index < count; index++) {
            if (strcmp(out[index], out[count]) == 0) {
                lex_fail(err, "DUP_DEP", out[count]);
                return 0;
            }
        }
        count++;
        if (comma == NULL) {
            break;
        }
        cursor = comma + 1;
    }
    *out_count = count;
    return 1;
}

int lex_parse_options(const TokenVec *tokens, int start,
                      const char *allowed[], int allowed_count,
                      LexOptions *out, CliError *err) {
    out->count = 0;
    for (int index = start; index < tokens->count; index++) {
        const char *token = tokens->items[index];
        const char *marker = strchr(token, '=');
        if (marker == NULL) {
            char detail[LEX_DETAIL_CAP];
            snprintf(detail, sizeof(detail), "option=%s", token);
            lex_fail(err, "ARGS", detail);
            return 0;
        }
        size_t key_length = (size_t)(marker - token);
        size_t value_length = strlen(marker + 1);
        if (key_length == 0 || key_length >= sizeof(out->items[0].key) ||
            value_length >= sizeof(out->items[0].value)) {
            lex_fail(err, "ARGS", "option=length");
            return 0;
        }
        char key[24];
        memcpy(key, token, key_length);
        key[key_length] = '\0';
        bool known = false;
        for (int allowed_index = 0; allowed_index < allowed_count;
             allowed_index++) {
            if (strcmp(allowed[allowed_index], key) == 0) {
                known = true;
            }
        }
        if (!known) {
            lex_fail(err, "OPT", key);
            return 0;
        }
        for (int prior = 0; prior < out->count; prior++) {
            if (strcmp(out->items[prior].key, key) == 0) {
                lex_fail(err, "DUP_OPT", key);
                return 0;
            }
        }
        if (value_length == 0) {
            char detail[LEX_DETAIL_CAP];
            snprintf(detail, sizeof(detail), "%s=", key);
            lex_fail(err, "ARGS", detail);
            return 0;
        }
        if (out->count >= LEX_OPT_CAP) {
            lex_fail(err, "ARGS", "too many options");
            return 0;
        }
        LexOption *slot = &out->items[out->count++];
        memcpy(slot->key, key, key_length + 1);
        memcpy(slot->value, marker + 1, value_length + 1);
    }
    return 1;
}

const char *lex_option_value(const LexOptions *options, const char *key) {
    for (int index = 0; index < options->count; index++) {
        if (strcmp(options->items[index].key, key) == 0) {
            return options->items[index].value;
        }
    }
    return NULL;
}
