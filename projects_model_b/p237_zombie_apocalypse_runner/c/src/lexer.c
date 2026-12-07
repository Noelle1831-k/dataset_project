#include "common.h"

#define MAX_TOKENS 16
#define MAX_PAIRS 8
#define TOKEN_CAP 64

typedef struct {
    const char *name;
    const char *required[5];
    const char *optional[6];
} CmdSpec;

static const CmdSpec SPECS[] = {
    {"DEPLOY", {"runner", "class", "pace", "health", NULL}, {NULL}},
    {"TICK", {"n", NULL}, {NULL}},
    {"RESTOCK", {"runner", "units", NULL}, {NULL}},
    {"ENGAGE", {"runner", "zombies", NULL}, {NULL}},
    {"ROLLBACK", {"steps", NULL}, {NULL}},
    {"FILTER", {NULL}, {"class", "status", "min_dist", "min_score", "top", NULL}},
    {"REPORT", {NULL}, {"top", NULL}},
    {"INSPECT", {"runner", NULL}, {NULL}},
};

static bool key_in(const char *key, const char *const *list) {
    int index = 0;
    while (list[index] != NULL) {
        if (strcmp(key, list[index]) == 0) {
            return true;
        }
        index += 1;
    }
    return false;
}

static const CmdSpec *find_spec(const char *name) {
    size_t total = sizeof(SPECS) / sizeof(SPECS[0]);
    for (size_t index = 0; index < total; ++index) {
        if (strcmp(name, SPECS[index].name) == 0) {
            return &SPECS[index];
        }
    }
    return NULL;
}

static int split_tokens(const char *line, char tokens[MAX_TOKENS][TOKEN_CAP]) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= MAX_TOKENS) {
            return -1;
        }
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= TOKEN_CAP) {
                return -1;
            }
            tokens[count][length] = *cursor;
            length += 1;
            cursor += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

bool lex_identifier(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return false;
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = text[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

static bool bounds_for(const char *key, int64_t *lo, int64_t *hi) {
    if (strcmp(key, "pace") == 0) { *lo = 1; *hi = 10; return true; }
    if (strcmp(key, "health") == 0) { *lo = 1; *hi = 100; return true; }
    if (strcmp(key, "n") == 0) { *lo = 1; *hi = 200; return true; }
    if (strcmp(key, "units") == 0) { *lo = 1; *hi = 100; return true; }
    if (strcmp(key, "zombies") == 0) { *lo = 1; *hi = 40; return true; }
    if (strcmp(key, "steps") == 0) { *lo = 1; *hi = 32; return true; }
    if (strcmp(key, "min_dist") == 0) { *lo = 0; *hi = 100000; return true; }
    if (strcmp(key, "min_score") == 0) { *lo = 0; *hi = 1000000; return true; }
    if (strcmp(key, "top") == 0) { *lo = 1; *hi = 10; return true; }
    return false;
}

static bool read_int(const char *raw, int64_t lo, int64_t hi, int64_t *value) {
    size_t length = strlen(raw);
    if (length < 1 || length > 9) {
        return false;
    }
    int64_t parsed = 0;
    for (size_t index = 0; index < length; ++index) {
        if (raw[index] < '0' || raw[index] > '9') {
            return false;
        }
        parsed = parsed * 10 + (raw[index] - '0');
    }
    if (parsed < lo || parsed > hi) {
        return false;
    }
    *value = parsed;
    return true;
}

static StatusCode apply_int(Args *args, const char *key, int64_t value) {
    if (strcmp(key, "pace") == 0) { args->pace = value; return ST_OK; }
    if (strcmp(key, "health") == 0) { args->health = value; return ST_OK; }
    if (strcmp(key, "n") == 0) { args->n = value; return ST_OK; }
    if (strcmp(key, "units") == 0) { args->units = value; return ST_OK; }
    if (strcmp(key, "zombies") == 0) { args->zombies = value; return ST_OK; }
    if (strcmp(key, "steps") == 0) { args->steps = value; return ST_OK; }
    if (strcmp(key, "min_dist") == 0) { args->min_dist = value; args->has_min_dist = true; return ST_OK; }
    if (strcmp(key, "min_score") == 0) { args->min_score = value; args->has_min_score = true; return ST_OK; }
    if (strcmp(key, "top") == 0) { args->top = value; args->has_top = true; return ST_OK; }
    return ST_UNKNOWN_KEY;
}

static StatusCode decode_values(Args *args, char keys[MAX_PAIRS][24],
                                char values[MAX_PAIRS][48], int pair_count) {
    for (int index = 0; index < pair_count; ++index) {
        const char *key = keys[index];
        const char *raw = values[index];
        if (strcmp(key, "runner") == 0) {
            if (!lex_identifier(raw)) {
                return ST_BAD_ARG;
            }
            snprintf(args->runner, ID_CAP, "%s", raw);
        } else if (strcmp(key, "class") == 0) {
            if (!dom_class_known(raw)) {
                return ST_BAD_ARG;
            }
            snprintf(args->archetype, sizeof(args->archetype), "%s", raw);
            args->has_class = true;
        } else if (strcmp(key, "status") == 0) {
            if (strcmp(raw, "ACTIVE") != 0 && strcmp(raw, "DOWNED") != 0 &&
                strcmp(raw, "EXTRACTED") != 0) {
                return ST_BAD_ARG;
            }
            snprintf(args->status, sizeof(args->status), "%s", raw);
            args->has_status = true;
        } else {
            int64_t lo = 0;
            int64_t hi = 0;
            int64_t value = 0;
            if (!bounds_for(key, &lo, &hi) || !read_int(raw, lo, hi, &value)) {
                return ST_BAD_ARG;
            }
            StatusCode status = apply_int(args, key, value);
            if (status != ST_OK) {
                return status;
            }
        }
    }
    return ST_OK;
}

StatusCode lex_decode(const char *line, Decoded *out) {
    memset(out, 0, sizeof(*out));
    char tokens[MAX_TOKENS][TOKEN_CAP];
    int count = split_tokens(line, tokens);
    if (count <= 0) {
        return ST_SYNTAX;
    }
    if (strlen(tokens[0]) >= sizeof(out->command)) {
        return ST_UNKNOWN_COMMAND;
    }
    for (size_t index = 0; tokens[0][index] != '\0'; ++index) {
        out->command[index] = (char)toupper((unsigned char)tokens[0][index]);
    }
    out->command[strlen(tokens[0])] = '\0';
    if (strcmp(out->command, "EXIT") == 0 || strcmp(out->command, "QUIT") == 0) {
        if (count != 1) {
            return ST_SYNTAX;
        }
        out->ok = true;
        out->code = ST_OK;
        return ST_OK;
    }
    const CmdSpec *spec = find_spec(out->command);
    if (spec == NULL) {
        return ST_UNKNOWN_COMMAND;
    }
    char keys[MAX_PAIRS][24];
    char values[MAX_PAIRS][48];
    int pair_count = 0;
    for (int index = 1; index < count; ++index) {
        const char *eq = strchr(tokens[index], '=');
        if (eq == NULL || eq == tokens[index] || eq[1] == '\0' ||
            strchr(eq + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        size_t key_length = (size_t)(eq - tokens[index]);
        size_t value_length = strlen(eq + 1);
        if (key_length >= 24 || value_length >= 48 || pair_count >= MAX_PAIRS) {
            return ST_SYNTAX;
        }
        for (int prior = 0; prior < pair_count; ++prior) {
            if (strncmp(keys[prior], tokens[index], key_length) == 0 &&
                keys[prior][key_length] == '\0') {
                return ST_SYNTAX;
            }
        }
        memcpy(keys[pair_count], tokens[index], key_length);
        keys[pair_count][key_length] = '\0';
        memcpy(values[pair_count], eq + 1, value_length + 1);
        pair_count += 1;
    }
    for (int index = 0; index < pair_count; ++index) {
        if (!key_in(keys[index], spec->required) && !key_in(keys[index], spec->optional)) {
            return ST_UNKNOWN_KEY;
        }
    }
    for (int index = 0; spec->required[index] != NULL; ++index) {
        bool found = false;
        for (int pair = 0; pair < pair_count; ++pair) {
            if (strcmp(keys[pair], spec->required[index]) == 0) {
                found = true;
            }
        }
        if (!found) {
            return ST_MISSING_ARG;
        }
    }
    StatusCode status = decode_values(&out->args, keys, values, pair_count);
    if (status != ST_OK) {
        return status;
    }
    out->ok = true;
    out->code = ST_OK;
    return ST_OK;
}

const char *lex_status_name(StatusCode code) {
    switch (code) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUPLICATE: return "DUPLICATE_ID";
        case ST_NOT_ACTIVE: return "NOT_ACTIVE";
        case ST_NO_SUPPLIES: return "NO_SUPPLIES";
        case ST_ROLLBACK_RANGE: return "ROLLBACK_RANGE";
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN_COMMAND: return "UNKNOWN_COMMAND";
        case ST_UNKNOWN_KEY: return "UNKNOWN_KEY";
        case ST_MISSING_ARG: return "MISSING_ARG";
    }
    return "INTERNAL";
}
