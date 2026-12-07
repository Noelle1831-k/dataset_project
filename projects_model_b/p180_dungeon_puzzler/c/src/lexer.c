#include "common.h"

static int is_ascii_alpha_str(const char *text) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        const int lower = (*p >= 'a' && *p <= 'z');
        const int upper = (*p >= 'A' && *p <= 'Z');
        if (!lower && !upper) {
            return 0;
        }
    }
    return 1;
}

static int is_lower_alpha_span(const char *text, size_t len) {
    if (len == 0) {
        return 0;
    }
    for (size_t i = 0; i < len; ++i) {
        if (text[i] < 'a' || text[i] > 'z') {
            return 0;
        }
    }
    return 1;
}

static int in_list(const char *const *items, int count, const char *value) {
    for (int i = 0; i < count; ++i) {
        if (strcmp(items[i], value) == 0) {
            return 1;
        }
    }
    return 0;
}

static int key_bounds(const char *key, i64 *lo, i64 *hi) {
    if (strcmp(key, "maxhp") == 0) { *lo = 10; *hi = 1000; return 1; }
    if (strcmp(key, "focus") == 0) { *lo = 1; *hi = 200; return 1; }
    if (strcmp(key, "tier") == 0) { *lo = TIER_MIN; *hi = TIER_MAX; return 1; }
    if (strcmp(key, "reward") == 0) { *lo = REWARD_MIN; *hi = REWARD_MAX; return 1; }
    if (strcmp(key, "cost") == 0) { *lo = COST_MIN; *hi = COST_MAX; return 1; }
    if (strcmp(key, "n") == 0) { *lo = 1; *hi = 1000; return 1; }
    if (strcmp(key, "minreward") == 0) { *lo = 0; *hi = REWARD_MAX; return 1; }
    if (strcmp(key, "k") == 0) { *lo = 0; *hi = 1000; return 1; }
    return 0;
}

static int schema_for(const char *cmd, const char *const **req, int *nreq,
                      const char *const **opt, int *nopt) {
    static const char *const init_opt[] = {"maxhp", "focus"};
    static const char *const room_req[] = {"id", "tier", "reward", "cost"};
    static const char *const move_req[] = {"room"};
    static const char *const rollback_req[] = {"n"};
    static const char *const filter_opt[] = {"state", "tier", "minreward", "id", "sort", "k"};
    *req = NULL;
    *nreq = 0;
    *opt = NULL;
    *nopt = 0;
    if (strcmp(cmd, "INIT") == 0) { *opt = init_opt; *nopt = 2; return 1; }
    if (strcmp(cmd, "ROOM") == 0) { *req = room_req; *nreq = 4; return 1; }
    if (strcmp(cmd, "ENTER") == 0 || strcmp(cmd, "HINT") == 0 ||
        strcmp(cmd, "SOLVE") == 0) { *req = move_req; *nreq = 1; return 1; }
    if (strcmp(cmd, "ROLLBACK") == 0) { *req = rollback_req; *nreq = 1; return 1; }
    if (strcmp(cmd, "FILTER") == 0) { *opt = filter_opt; *nopt = 6; return 1; }
    if (strcmp(cmd, "STATS") == 0 || strcmp(cmd, "EXIT") == 0 ||
        strcmp(cmd, "QUIT") == 0) { return 1; }
    return 0;
}

static int args_has(const Args *args, const char *key) {
    for (int i = 0; i < args->n; ++i) {
        if (strcmp(args->keys[i], key) == 0) {
            return 1;
        }
    }
    return 0;
}

static int id_charset_ok(const char *text, size_t len) {
    for (size_t i = 0; i < len; ++i) {
        const char ch = text[i];
        const int alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        const int digit = (ch >= '0' && ch <= '9');
        if (alpha || digit || ch == '-' || ch == '_') {
            continue;
        }
        return 0;
    }
    return 1;
}

char *lex_trim(char *text) {
    char *start = text;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        ++start;
    }
    char *end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) {
        --end;
    }
    *end = '\0';
    return start;
}

int lex_int_value(const char *text, i64 *out) {
    if (text == NULL || text[0] == '\0' || strlen(text) > 9) {
        return 0;
    }
    i64 value = 0;
    for (const char *p = text; *p != '\0'; ++p) {
        if (*p < '0' || *p > '9') {
            return 0;
        }
        value = value * 10 + (*p - '0');
    }
    *out = value;
    return 1;
}

int lex_valid_id(const char *text) {
    if (text == NULL) {
        return 0;
    }
    const size_t len = strlen(text);
    if (len == 0 || len > MAX_ID_LEN) {
        return 0;
    }
    return id_charset_ok(text, len);
}

const char *lex_arg_str(const Args *args, const char *key) {
    for (int i = 0; i < args->n; ++i) {
        if (strcmp(args->keys[i], key) == 0) {
            return args->vals[i];
        }
    }
    return NULL;
}

i64 lex_arg_int(const Args *args, const char *key, i64 fallback) {
    const char *text = lex_arg_str(args, key);
    i64 parsed = 0;
    if (text == NULL || !lex_int_value(text, &parsed)) {
        return fallback;
    }
    return parsed;
}

int lex_parse_line(const char *line, char *cmd, Args *args, char *err, size_t err_cap) {
    char tokens[12][MAX_TOKEN_LEN + 1];
    int nt = 0;
    int too_long = 0;
    size_t index = 0;
    const size_t len = strlen(line);
    args->n = 0;
    cmd[0] = '\0';
    err[0] = '\0';
    while (index < len) {
        while (index < len && isspace((unsigned char)line[index])) {
            ++index;
        }
        if (index >= len) {
            break;
        }
        const size_t start = index;
        while (index < len && !isspace((unsigned char)line[index])) {
            ++index;
        }
        const size_t tlen = index - start;
        if (nt < 12) {
            if (tlen <= MAX_TOKEN_LEN) {
                memcpy(tokens[nt], line + start, tlen);
                tokens[nt][tlen] = '\0';
            } else {
                too_long = 1;
            }
            ++nt;
        } else {
            ++nt;
        }
    }
    if (nt == 0) {
        return 0;
    }
    if (nt > MAX_TOKENS) {
        snprintf(err, err_cap, "ERR SYNTAX too_many_tokens");
        return 0;
    }
    if (too_long || !is_ascii_alpha_str(tokens[0])) {
        snprintf(err, err_cap, "ERR SYNTAX bad_token");
        return 0;
    }
    for (const char *p = tokens[0]; *p != '\0'; ++p) {
        const char ch = (*p >= 'a' && *p <= 'z') ? (char)(*p - 'a' + 'A') : *p;
        cmd[p - tokens[0]] = ch;
    }
    cmd[strlen(tokens[0])] = '\0';
    for (int t = 1; t < nt; ++t) {
        const char *token = tokens[t];
        const char *eq = strchr(token, '=');
        if (eq == NULL || strchr(eq + 1, '=') != NULL) {
            snprintf(err, err_cap, "ERR SYNTAX bad_token");
            return 0;
        }
        const size_t klen = (size_t)(eq - token);
        const char *value = eq + 1;
        if (klen == 0 || klen > 15 || value[0] == '\0' ||
            !is_lower_alpha_span(token, klen)) {
            snprintf(err, err_cap, "ERR SYNTAX bad_token");
            return 0;
        }
        for (int m = 0; m < args->n; ++m) {
            if (strlen(args->keys[m]) == klen &&
                memcmp(args->keys[m], token, klen) == 0) {
                snprintf(err, err_cap, "ERR SYNTAX dup_key=%s", args->keys[m]);
                return 0;
            }
        }
        if (args->n >= LEX_ARG_MAX) {
            snprintf(err, err_cap, "ERR SYNTAX too_many_tokens");
            return 0;
        }
        memcpy(args->keys[args->n], token, klen);
        args->keys[args->n][klen] = '\0';
        snprintf(args->vals[args->n], sizeof(args->vals[args->n]), "%s", value);
        args->n += 1;
    }
    return 1;
}

int lex_validate(const char *cmd, const Args *args, char *err, size_t err_cap) {
    const char *const *req = NULL;
    const char *const *opt = NULL;
    int nreq = 0;
    int nopt = 0;
    if (!schema_for(cmd, &req, &nreq, &opt, &nopt)) {
        snprintf(err, err_cap, "ERR SYNTAX unknown_cmd=%s", cmd);
        return 0;
    }
    for (int i = 0; i < args->n; ++i) {
        const char *key = args->keys[i];
        if (in_list(req, nreq, key) || in_list(opt, nopt, key)) {
            continue;
        }
        i64 lo = 0;
        i64 hi = 0;
        if (key_bounds(key, &lo, &hi) || strcmp(key, "state") == 0 ||
            strcmp(key, "sort") == 0 || strcmp(key, "id") == 0 ||
            strcmp(key, "room") == 0) {
            snprintf(err, err_cap, "ERR SYNTAX extra_arg");
            return 0;
        }
        snprintf(err, err_cap, "ERR SYNTAX unknown_key=%s", key);
        return 0;
    }
    for (int i = 0; i < nreq; ++i) {
        if (!args_has(args, req[i])) {
            snprintf(err, err_cap, "ERR SYNTAX missing_key=%s", req[i]);
            return 0;
        }
    }
    for (int i = 0; i < args->n; ++i) {
        const char *key = args->keys[i];
        const char *value = args->vals[i];
        if (strcmp(key, "id") == 0 || strcmp(key, "room") == 0) {
            if (!lex_valid_id(value)) {
                snprintf(err, err_cap, "ERR ARG %s", key);
                return 0;
            }
            continue;
        }
        if (strcmp(key, "state") == 0) {
            if (strcmp(value, "LOCKED") != 0 && strcmp(value, "OPEN") != 0 &&
                strcmp(value, "SOLVED") != 0) {
                snprintf(err, err_cap, "ERR ARG state");
                return 0;
            }
            continue;
        }
        if (strcmp(key, "sort") == 0) {
            if (strcmp(value, "id") != 0 && strcmp(value, "reward") != 0 &&
                strcmp(value, "tier") != 0) {
                snprintf(err, err_cap, "ERR ARG sort");
                return 0;
            }
            continue;
        }
        i64 lo = 0;
        i64 hi = 0;
        i64 parsed = 0;
        key_bounds(key, &lo, &hi);
        if (!lex_int_value(value, &parsed) || parsed < lo || parsed > hi) {
            snprintf(err, err_cap, "ERR ARG %s", key);
            return 0;
        }
    }
    return 1;
}
