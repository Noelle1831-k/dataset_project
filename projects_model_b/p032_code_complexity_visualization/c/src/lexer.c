#include "common.h"

static void copy_cap(char *dst, size_t cap, const char *src) {
    if (cap == 0) return;
    strncpy(dst, src, cap - 1);
    dst[cap - 1] = '\0';
}

const char *lex_find(const ParsedLine *line, const char *key) {
    int index;
    for (index = 0; index < line->pair_count; ++index) {
        if (strcmp(line->pairs[index].key, key) == 0) {
            return line->pairs[index].value;
        }
    }
    return NULL;
}

StatusCode lex_parse_line(const char *line, ParsedLine *out) {
    char work[8192];
    char *token;
    if (strlen(line) >= sizeof(work)) return ST_BAD_ARG;
    copy_cap(work, sizeof(work), line);
    memset(out, 0, sizeof(*out));
    token = strtok(work, " \t\r\n");
    if (token == NULL || strlen(token) >= sizeof(out->command)) return ST_BAD_ARG;
    copy_cap(out->command, sizeof(out->command), token);
    for (size_t i = 0; out->command[i] != '\0'; ++i) {
        out->command[i] = (char)toupper((unsigned char)out->command[i]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *marker = strchr(token, '=');
        char key[16];
        if (out->pair_count >= MAX_PAIRS) return ST_BAD_ARG;
        if (marker == NULL) return ST_SYNTAX;
        if (marker == token || marker[1] == '\0') return ST_BAD_ARG;
        if ((size_t)(marker - token) >= sizeof(key) ||
            strlen(marker + 1) >= TOKEN_CAP) return ST_BAD_ARG;
        copy_cap(key, sizeof(key), token);
        key[marker - token] = '\0';
        for (size_t i = 0; key[i] != '\0'; ++i) {
            key[i] = (char)tolower((unsigned char)key[i]);
        }
        if (lex_find(out, key) != NULL) return ST_BAD_ARG;
        copy_cap(out->pairs[out->pair_count].key,
                 sizeof(out->pairs[out->pair_count].key), key);
        copy_cap(out->pairs[out->pair_count].value, TOKEN_CAP, marker + 1);
        out->pair_count += 1;
    }
    return ST_OK;
}

StatusCode lex_parse_uint(const char *value, int64_t low, int64_t high,
                          int64_t *out) {
    int64_t parsed = 0;
    if (value == NULL || *value == '\0') return ST_BAD_ARG;
    for (const char *cursor = value; *cursor != '\0'; ++cursor) {
        if (!isdigit((unsigned char)*cursor)) return ST_BAD_ARG;
        parsed = parsed * 10 + (int64_t)(*cursor - '0');
        if (parsed > high) return ST_BAD_ARG;
    }
    if (parsed < low) return ST_BAD_ARG;
    *out = parsed;
    return ST_OK;
}

StatusCode lex_parse_choice(const char *value, const char *const *choices,
                            int choice_count, char *out, size_t cap) {
    char lowered[32];
    if (value == NULL || strlen(value) >= sizeof(lowered)) return ST_BAD_ARG;
    copy_cap(lowered, sizeof(lowered), value);
    for (size_t i = 0; lowered[i] != '\0'; ++i) {
        lowered[i] = (char)tolower((unsigned char)lowered[i]);
    }
    for (int i = 0; i < choice_count; ++i) {
        if (strcmp(lowered, choices[i]) == 0) {
            copy_cap(out, cap, lowered);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_ensure_keys(const ParsedLine *line, const char *const *allowed,
                           int allowed_count, const char *const *required,
                           int required_count) {
    for (int i = 0; i < line->pair_count; ++i) {
        bool known = false;
        for (int j = 0; j < allowed_count; ++j) {
            if (strcmp(line->pairs[i].key, allowed[j]) == 0) known = true;
        }
        if (!known) return ST_BAD_ARG;
    }
    for (int i = 0; i < required_count; ++i) {
        if (lex_find(line, required[i]) == NULL) return ST_BAD_ARG;
    }
    return ST_OK;
}

static StatusCode read_metric(const ParsedLine *line, const char *key,
                              int64_t low, int64_t high, bool *present,
                              int64_t *slot) {
    const char *value = lex_find(line, key);
    if (value == NULL) return ST_OK;
    *present = true;
    return lex_parse_uint(value, low, high, slot);
}

StatusCode lex_parse_metrics(const ParsedLine *line, MetricUpdate *out,
                             bool need_any) {
    StatusCode status;
    memset(out, 0, sizeof(*out));
    status = read_metric(line, "loc", 1, 100000, &out->has_loc, &out->loc);
    if (status != ST_OK) return status;
    status = read_metric(line, "cyclo", 1, 10000, &out->has_cyclo, &out->cyclo);
    if (status != ST_OK) return status;
    status = read_metric(line, "depth", 0, 1000, &out->has_depth, &out->depth);
    if (status != ST_OK) return status;
    status = read_metric(line, "dup", 0, 1000, &out->has_dup, &out->dup);
    if (status != ST_OK) return status;
    if (need_any && !out->has_loc && !out->has_cyclo &&
        !out->has_depth && !out->has_dup) return ST_BAD_ARG;
    if (out->has_loc && out->has_dup && out->dup > out->loc) return ST_BAD_ARG;
    return ST_OK;
}
