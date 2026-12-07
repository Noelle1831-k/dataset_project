#include "common.h"

const char *st_text(StatusCode status) {
    switch (status) {
    case ST_OK: return "OK";
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_DUP_ID: return "DUP_ID";
    case ST_RANGE: return "RANGE";
    }
    return "ARG";
}

StatusCode lex_line(const char *line, ParsedLine *out) {
    char work[512];
    snprintf(work, sizeof(work), "%s", line);
    memset(out, 0, sizeof(*out));
    char *token = strtok(work, " \t\r\n");
    if (token == NULL) {
        return ST_EMPTY;
    }
    if (strlen(token) >= sizeof(out->command)) {
        return ST_BAD_ARG;
    }
    snprintf(out->command, sizeof(out->command), "%s", token);
    for (char *p = out->command; *p != '\0'; ++p) {
        *p = (char)toupper((unsigned char)*p);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (out->npairs >= MAX_PAIRS) {
            return ST_BAD_ARG;
        }
        char *equal = strchr(token, '=');
        if (equal == NULL || equal == token || equal[1] == '\0') {
            return ST_BAD_ARG;
        }
        *equal = '\0';
        const char *key = token;
        const char *value = equal + 1;
        if (strlen(key) >= sizeof(out->pairs[0].key)
            || strlen(value) >= sizeof(out->pairs[0].value)) {
            return ST_BAD_ARG;
        }
        for (int i = 0; i < out->npairs; ++i) {
            if (strcmp(out->pairs[i].key, key) == 0) {
                return ST_BAD_ARG;
            }
        }
        snprintf(out->pairs[out->npairs].key, sizeof(out->pairs[0].key), "%s", key);
        snprintf(out->pairs[out->npairs].value, sizeof(out->pairs[0].value), "%s", value);
        ++out->npairs;
    }
    return ST_OK;
}

static const char *pair_value(const ParsedLine *line, const char *key) {
    for (int i = 0; i < line->npairs; ++i) {
        if (strcmp(line->pairs[i].key, key) == 0) {
            return line->pairs[i].value;
        }
    }
    return NULL;
}

StatusCode lex_int(const ParsedLine *line, const char *key, bool required,
                   int64_t fallback, int64_t *out) {
    const char *raw = pair_value(line, key);
    if (raw == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        *out = fallback;
        return ST_OK;
    }
    if (raw[0] == '+') {
        ++raw;
    }
    if (raw[0] == '\0') {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (const char *p = raw; *p != '\0'; ++p) {
        if (*p < '0' || *p > '9') {
            return ST_BAD_ARG;
        }
        value = value * 10 + (*p - '0');
        if (value > 1000000000LL) {
            return ST_RANGE;
        }
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_id(const ParsedLine *line, char *out) {
    const char *raw = pair_value(line, "id");
    if (raw == NULL || raw[0] == '\0' || strlen(raw) >= ID_CAP) {
        return ST_BAD_ARG;
    }
    for (const char *p = raw; *p != '\0'; ++p) {
        if (!isalnum((unsigned char)*p) && *p != '_' && *p != '-') {
            return ST_BAD_ARG;
        }
    }
    snprintf(out, ID_CAP, "%s", raw);
    return ST_OK;
}

StatusCode lex_enum(const ParsedLine *line, const char *key,
                    const char *const *allowed, int nallowed, bool required,
                    const char *fallback, char *out) {
    const char *raw = pair_value(line, key);
    if (raw == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        snprintf(out, 16, "%s", fallback == NULL ? "" : fallback);
        return ST_OK;
    }
    char lower[32];
    if (strlen(raw) >= sizeof(lower)) {
        return ST_BAD_ARG;
    }
    snprintf(lower, sizeof(lower), "%s", raw);
    for (char *p = lower; *p != '\0'; ++p) {
        *p = (char)tolower((unsigned char)*p);
    }
    for (int i = 0; i < nallowed; ++i) {
        if (strcmp(lower, allowed[i]) == 0) {
            snprintf(out, 16, "%s", lower);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode require_range(int64_t value, int64_t low, int64_t high, int64_t *out) {
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode reject_keys(const ParsedLine *line, const char *const *allowed, int nallowed) {
    for (int i = 0; i < line->npairs; ++i) {
        bool found = false;
        for (int j = 0; j < nallowed; ++j) {
            if (strcmp(line->pairs[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
