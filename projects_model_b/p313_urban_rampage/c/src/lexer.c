#include "common.h"

bool lex_is_scalar(const char *text) {
    size_t i;
    size_t len;
    if (text == NULL) {
        return false;
    }
    len = strlen(text);
    if (len == 0 || len > VID_MAX) {
        return false;
    }
    for (i = 0; i < len; i += 1) {
        char ch = text[i];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_has_arg(const ParsedLine *line, const char *key) {
    int i;
    for (i = 0; i < line->argc; i += 1) {
        if (strcmp(line->args[i].key, key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_find_arg(const ParsedLine *line, const char *key) {
    int i;
    for (i = 0; i < line->argc; i += 1) {
        if (strcmp(line->args[i].key, key) == 0) {
            return line->args[i].value;
        }
    }
    return NULL;
}

ParsedLine lex_parse(const char *raw) {
    ParsedLine out;
    const char *p = raw;
    char token[TOKEN_MAX];
    int len = 0;
    int i;
    memset(&out, 0, sizeof(out));
    while (*p != '\0' && isspace((unsigned char)*p)) {
        p += 1;
    }
    if (*p == '\0') {
        return out;
    }
    while (*p != '\0' && !isspace((unsigned char)*p) && len < CMD_MAX) {
        out.command[len] = (char)toupper((unsigned char)*p);
        len += 1;
        p += 1;
    }
    if (*p != '\0' && !isspace((unsigned char)*p)) {
        snprintf(out.code, sizeof(out.code), "ERR SYNTAX");
        return out;
    }
    out.command[len] = '\0';
    for (i = 0; i < len; i += 1) {
        if (!isalpha((unsigned char)out.command[i])) {
            snprintf(out.code, sizeof(out.code), "ERR SYNTAX");
            return out;
        }
    }
    while (true) {
        const char *eq;
        int tlen = 0;
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            if (tlen >= TOKEN_MAX - 1) {
                snprintf(out.code, sizeof(out.code), "ERR SYNTAX");
                return out;
            }
            token[tlen] = *p;
            tlen += 1;
            p += 1;
        }
        token[tlen] = '\0';
        eq = strchr(token, '=');
        if (eq == NULL || eq == token || eq[1] == '\0') {
            snprintf(out.code, sizeof(out.code), "ERR SYNTAX");
            return out;
        }
        if ((size_t)(eq - token) > KEY_MAX || strlen(eq + 1) > VAL_MAX || out.argc >= MAX_ARGS) {
            snprintf(out.code, sizeof(out.code), "ERR SYNTAX");
            return out;
        }
        {
            char key[KEY_MAX + 1];
            size_t klen = (size_t)(eq - token);
            memcpy(key, token, klen);
            key[klen] = '\0';
            if (lex_has_arg(&out, key)) {
                snprintf(out.code, sizeof(out.code), "ERR SYNTAX");
                return out;
            }
            memcpy(out.args[out.argc].key, token, klen);
            out.args[out.argc].key[klen] = '\0';
            snprintf(out.args[out.argc].value, sizeof(out.args[out.argc].value), "%s", eq + 1);
            out.argc += 1;
        }
    }
    out.ok = true;
    return out;
}

IntResult lex_require_int(const ParsedLine *line, const char *key, int64_t low, int64_t high) {
    IntResult result;
    const char *raw = lex_find_arg(line, key);
    const char *digits;
    memset(&result, 0, sizeof(result));
    if (raw == NULL) {
        snprintf(result.code, sizeof(result.code), "ERR ARG %s", key);
        return result;
    }
    digits = raw;
    if (*digits == '-') {
        digits += 1;
    }
    if (*digits == '\0') {
        snprintf(result.code, sizeof(result.code), "ERR ARG %s", key);
        return result;
    }
    while (*digits != '\0') {
        if (!isdigit((unsigned char)*digits)) {
            snprintf(result.code, sizeof(result.code), "ERR ARG %s", key);
            return result;
        }
        digits += 1;
    }
    result.value = (int64_t)strtoll(raw, NULL, 10);
    if (result.value < low || result.value > high) {
        snprintf(result.code, sizeof(result.code), "ERR RANGE %s", key);
        return result;
    }
    result.ok = true;
    return result;
}

IdResult lex_require_id(const ParsedLine *line, const char *key) {
    IdResult result;
    const char *raw = lex_find_arg(line, key);
    memset(&result, 0, sizeof(result));
    if (raw == NULL || !lex_is_scalar(raw)) {
        snprintf(result.code, sizeof(result.code), "ERR ARG %s", key);
        return result;
    }
    result.ok = true;
    snprintf(result.value, sizeof(result.value), "%s", raw);
    return result;
}

TrackResult lex_require_track(const ParsedLine *line, const char *const *allowed, int nallowed) {
    TrackResult result;
    const char *raw = lex_find_arg(line, "track");
    int i;
    memset(&result, 0, sizeof(result));
    if (raw == NULL) {
        snprintf(result.code, sizeof(result.code), "ERR ARG track");
        return result;
    }
    for (i = 0; i < nallowed; i += 1) {
        if (strcmp(raw, allowed[i]) == 0) {
            result.ok = true;
            snprintf(result.value, sizeof(result.value), "%s", raw);
            return result;
        }
    }
    snprintf(result.code, sizeof(result.code), "ERR RANGE track");
    return result;
}

bool lex_reject_unknown(const ParsedLine *line, const char *const *allowed,
                        int nallowed, char *stray) {
    int i;
    int j;
    for (i = 0; i < line->argc; i += 1) {
        bool known = false;
        for (j = 0; j < nallowed; j += 1) {
            if (strcmp(line->args[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            snprintf(stray, KEY_MAX + 1, "%s", line->args[i].key);
            return true;
        }
    }
    return false;
}
