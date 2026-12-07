#include "common.h"

static const char *const kCommands[] = {
    "REGISTER", "MILESTONE", "UPDATE", "REPORT",
    "FILTER", "LEADERBOARD", "ROLLBACK", "EXIT", "QUIT"
};

const char *status_code(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_RANGE: return "RANGE";
        case ST_SYNTAX: return "SYNTAX";
        case ST_DUP_ID: return "DUP_ID";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_LOCKED: return "LOCKED";
        case ST_EMPTY: return "EMPTY";
        case ST_UNKNOWN: return "UNKNOWN_CMD";
        case ST_OK: break;
    }
    return "OK";
}

const char *lex_find(const Lexed *lexed, const char *key) {
    for (int i = 0; i < lexed->pair_count; ++i) {
        if (strcmp(lexed->pairs[i].key, key) == 0) {
            return lexed->pairs[i].value;
        }
    }
    return NULL;
}

bool lex_has(const Lexed *lexed, const char *key) {
    return lex_find(lexed, key) != NULL;
}

static bool lex_is_int(const char *text) {
    size_t start = 0;
    size_t length = strlen(text);
    if (length > 0 && (text[0] == '+' || text[0] == '-')) {
        start = 1;
    }
    if (start >= length) {
        return false;
    }
    for (size_t i = start; i < length; ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

StatusCode lex_line(const char *line, Lexed *out) {
    if (strlen(line) > 4096) {
        return ST_SYNTAX;
    }
    char work[LINE_CAP];
    strcpy(work, line);
    out->pair_count = 0;
    out->command[0] = '\0';
    char *save = NULL;
    char *token = strtok_r(work, " \t\r\n\f\v", &save);
    if (token == NULL) {
        return ST_SYNTAX;
    }
    size_t length = strlen(token);
    if (length >= sizeof(out->command)) {
        return ST_UNKNOWN;
    }
    for (size_t i = 0; i < length; ++i) {
        out->command[i] = (char)toupper((unsigned char)token[i]);
    }
    out->command[length] = '\0';
    bool known = false;
    for (size_t i = 0; i < sizeof(kCommands) / sizeof(kCommands[0]); ++i) {
        if (strcmp(out->command, kCommands[i]) == 0) {
            known = true;
            break;
        }
    }
    if (!known) {
        return ST_UNKNOWN;
    }
    while ((token = strtok_r(NULL, " \t\r\n\f\v", &save)) != NULL) {
        char *cut = strchr(token, '=');
        if (cut == NULL || cut == token || cut[1] == '\0') {
            return ST_SYNTAX;
        }
        if (out->pair_count >= PAIR_CAP) {
            return ST_BAD_ARG;
        }
        size_t key_length = (size_t)(cut - token);
        if (key_length >= PAIR_KEY_CAP || strlen(cut + 1) >= PAIR_VALUE_CAP) {
            return ST_BAD_ARG;
        }
        LexPair *pair = &out->pairs[out->pair_count];
        for (size_t i = 0; i < key_length; ++i) {
            pair->key[i] = (char)tolower((unsigned char)token[i]);
        }
        pair->key[key_length] = '\0';
        strcpy(pair->value, cut + 1);
        for (int i = 0; i < out->pair_count; ++i) {
            if (strcmp(out->pairs[i].key, pair->key) == 0) {
                return ST_BAD_ARG;
            }
        }
        out->pair_count += 1;
    }
    return ST_OK;
}

StatusCode lex_int(const Lexed *lexed, const char *key, int64_t low, int64_t high,
                   bool required, int64_t fallback, int64_t *out) {
    const char *text = lex_find(lexed, key);
    if (text == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        *out = fallback;
        return ST_OK;
    }
    if (!lex_is_int(text)) {
        return ST_BAD_ARG;
    }
    int64_t value = (int64_t)strtoll(text, NULL, 10);
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_word(const Lexed *lexed, const char *key, const char *const *allowed,
                    int allowed_count, bool required, const char *fallback,
                    char *out, size_t cap) {
    const char *text = lex_find(lexed, key);
    if (text == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        snprintf(out, cap, "%s", fallback);
        return ST_OK;
    }
    size_t length = strlen(text);
    if (length >= cap) {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < length; ++i) {
        out[i] = (char)tolower((unsigned char)text[i]);
    }
    out[length] = '\0';
    for (int i = 0; i < allowed_count; ++i) {
        if (strcmp(out, allowed[i]) == 0) {
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_require(const Lexed *lexed, const char *key, char *out, size_t cap) {
    const char *text = lex_find(lexed, key);
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    size_t length = strlen(text);
    if (length >= cap) {
        return ST_BAD_ARG;
    }
    strcpy(out, text);
    return ST_OK;
}

StatusCode lex_reject_extra(const Lexed *lexed, const char *const *allowed, int count) {
    for (int i = 0; i < lexed->pair_count; ++i) {
        bool ok = false;
        for (int j = 0; j < count; ++j) {
            if (strcmp(lexed->pairs[i].key, allowed[j]) == 0) {
                ok = true;
                break;
            }
        }
        if (!ok) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
