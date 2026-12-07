#include "common.h"

static const char *const kRegisterKeys[] = {"id", "member", "instrument", "tempo", "bars", "level"};
static const char *const kUpdateKeys[] = {"id", "field", "value"};
static const char *const kRemoveKeys[] = {"id"};
static const char *const kRollbackKeys[] = {"n"};
static const char *const kFilterKeys[] = {"instrument", "minlevel", "maxtempo", "sort"};
static const char *const kFilterRequired[] = {"instrument"};
static const char *const kLeaderboardKeys[] = {"k"};
static const char *const kInspectKeys[] = {"id"};

typedef struct {
    const char *command;
    const char *const *allowed;
    int allowed_count;
    const char *const *required;
    int required_count;
} KeySpec;

static const KeySpec kSpecs[] = {
    {"REGISTER", kRegisterKeys, 6, kRegisterKeys, 6},
    {"UPDATE", kUpdateKeys, 3, kUpdateKeys, 3},
    {"REMOVE", kRemoveKeys, 1, kRemoveKeys, 1},
    {"ROLLBACK", kRollbackKeys, 1, kRollbackKeys, 1},
    {"FILTER", kFilterKeys, 4, kFilterRequired, 1},
    {"LEADERBOARD", kLeaderboardKeys, 1, kLeaderboardKeys, 1},
    {"REPORT", NULL, 0, NULL, 0},
    {"INSPECT", kInspectKeys, 1, kInspectKeys, 1},
    {"EXIT", NULL, 0, NULL, 0},
    {"QUIT", NULL, 0, NULL, 0},
};

static const int kSpecCount = (int)(sizeof(kSpecs) / sizeof(kSpecs[0]));

static const KeySpec *lex_spec(const char *command) {
    for (int i = 0; i < kSpecCount; i += 1) {
        if (strcmp(kSpecs[i].command, command) == 0) {
            return &kSpecs[i];
        }
    }
    return NULL;
}

const char *lex_status_text(StatusCode status) {
    switch (status) {
        case ST_SYNTAX:
            return "SYNTAX";
        case ST_BAD_ARG:
            return "BAD_ARG";
        case ST_NOT_FOUND:
            return "NOT_FOUND";
        case ST_EMPTY:
            return "EMPTY";
        case ST_DUPLICATE:
            return "DUPLICATE";
        case ST_NO_HISTORY:
            return "NO_HISTORY";
        case ST_UNKNOWN_CMD:
            return "UNKNOWN_CMD";
        default:
            return "OK";
    }
}

const char *args_get(const Args *args, const char *key) {
    for (int i = 0; i < args->count; i += 1) {
        if (strcmp(args->items[i].key, key) == 0) {
            return args->items[i].value;
        }
    }
    return NULL;
}

bool args_has(const Args *args, const char *key) {
    return args_get(args, key) != NULL;
}

void lex_lower_copy(const char *text, char *out, size_t cap) {
    const size_t length = strlen(text);
    if (length >= cap) {
        out[0] = '\0';
        return;
    }
    for (size_t i = 0; i < length; i += 1) {
        out[i] = (char)tolower((unsigned char)text[i]);
    }
    out[length] = '\0';
}

bool lex_is_name(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > FMJ_NAME_MAX) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        const char ch = text[i];
        const bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                           (ch >= '0' && ch <= '9');
        if (!alnum && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_to_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    const size_t length = strlen(raw);
    size_t start = 0;
    bool negative = false;
    if (length > 0 && (raw[0] == '+' || raw[0] == '-')) {
        negative = raw[0] == '-';
        start = 1;
    }
    const size_t digits = length - start;
    if (digits == 0 || digits > 10) {
        return false;
    }
    int64_t value = 0;
    for (size_t i = start; i < length; i += 1) {
        if (raw[i] < '0' || raw[i] > '9') {
            return false;
        }
        value = value * 10 + (int64_t)(raw[i] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < -FMJ_ABS_MAX || value > FMJ_ABS_MAX) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_split(const char *line, ParsedLine *parsed) {
    parsed->token_count = 0;
    parsed->command[0] = '\0';
    parsed->status = ST_OK;
    char token[FMJ_TOKEN_MAX];
    bool seen_command = false;
    const char *cursor = line;
    for (;;) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        int used = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (used >= FMJ_TOKEN_MAX - 1) {
                parsed->status = ST_SYNTAX;
                return false;
            }
            token[used] = *cursor;
            used += 1;
            cursor += 1;
        }
        token[used] = '\0';
        if (!seen_command) {
            if (strchr(token, '=') != NULL || used > FMJ_NAME_MAX) {
                parsed->status = ST_SYNTAX;
                return false;
            }
            memcpy(parsed->command, token, (size_t)used + 1);
            for (int i = 0; i < used; i += 1) {
                parsed->command[i] = (char)toupper((unsigned char)parsed->command[i]);
            }
            seen_command = true;
            continue;
        }
        if (parsed->token_count >= FMJ_MAX_TOKENS) {
            parsed->status = ST_SYNTAX;
            return false;
        }
        memcpy(parsed->tokens[parsed->token_count], token, (size_t)used + 1);
        parsed->token_count += 1;
    }
    return seen_command;
}

bool lex_known_command(const char *command) {
    return lex_spec(command) != NULL;
}

bool lex_decode(const ParsedLine *parsed, Args *args, StatusCode *err) {
    const KeySpec *spec = lex_spec(parsed->command);
    args->count = 0;
    *err = ST_OK;
    if (spec == NULL) {
        *err = ST_UNKNOWN_CMD;
        return false;
    }
    for (int i = 0; i < parsed->token_count; i += 1) {
        const char *token = parsed->tokens[i];
        const char *equals = strchr(token, '=');
        if (equals == NULL) {
            *err = ST_SYNTAX;
            return false;
        }
        const size_t key_len = (size_t)(equals - token);
        if (key_len == 0 || key_len >= FMJ_KEY_MAX || equals[1] == '\0') {
            *err = ST_BAD_ARG;
            return false;
        }
        char key[FMJ_KEY_MAX];
        for (size_t j = 0; j < key_len; j += 1) {
            key[j] = (char)tolower((unsigned char)token[j]);
        }
        key[key_len] = '\0';
        for (int j = 0; j < args->count; j += 1) {
            if (strcmp(args->items[j].key, key) == 0) {
                *err = ST_SYNTAX;
                return false;
            }
        }
        bool allowed = false;
        for (int j = 0; j < spec->allowed_count; j += 1) {
            if (strcmp(spec->allowed[j], key) == 0) {
                allowed = true;
                break;
            }
        }
        if (!allowed || args->count >= FMJ_ARG_MAX) {
            *err = ST_BAD_ARG;
            return false;
        }
        memcpy(args->items[args->count].key, key, key_len + 1);
        strcpy(args->items[args->count].value, equals + 1);
        args->count += 1;
    }
    for (int i = 0; i < spec->required_count; i += 1) {
        if (!args_has(args, spec->required[i])) {
            *err = ST_BAD_ARG;
            return false;
        }
    }
    return true;
}
