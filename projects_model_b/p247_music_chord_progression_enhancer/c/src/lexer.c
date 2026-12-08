#include "common.h"

int lex_tokenize(const char *line, TokenList *out) {
    out->count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (out->count >= MAX_TOKENS) {
            return 0;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        size_t length = (size_t)(cursor - start);
        if (length >= MAX_TOKEN) {
            return 0;
        }
        memcpy(out->tokens[out->count], start, length);
        out->tokens[out->count][length] = '\0';
        out->count += 1;
    }
    return 1;
}

int lex_id(const char *token, char out[17], const char **error) {
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        *error = "ERR BAD_ID";
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        char value = token[index];
        if (value >= 'a' && value <= 'z') {
            value = (char)(value - 'a' + 'A');
        }
        bool valid = (value >= 'A' && value <= 'Z') || (value >= '0' && value <= '9') || value == '_';
        if (!valid) {
            *error = "ERR BAD_ID";
            return 0;
        }
        out[index] = value;
    }
    out[length] = '\0';
    return 1;
}

int lex_root(const char *token, char *out, const char **error) {
    if (token[0] == '\0' || token[1] != '\0') {
        *error = "ERR BAD_ROOT";
        return 0;
    }
    char root = (char)toupper((unsigned char)token[0]);
    if (strchr("CDEFGAB", root) == NULL) {
        *error = "ERR BAD_ROOT";
        return 0;
    }
    *out = root;
    return 1;
}

int lex_quality(const char *token, QualityCode *out, const char **error) {
    char lower[5];
    size_t length = strlen(token);
    if (length < 1 || length > 4) {
        *error = "ERR BAD_QUALITY";
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        lower[index] = (char)tolower((unsigned char)token[index]);
    }
    lower[length] = '\0';
    int quality = dom_quality_from_name(lower);
    if (quality < 0) {
        *error = "ERR BAD_QUALITY";
        return 0;
    }
    *out = (QualityCode)quality;
    return 1;
}

int lex_integer(const char *token, int low, int high, const char *code, int *out) {
    if (*token == '\0') {
        return 0;
    }
    int value = 0;
    for (const char *cursor = token; *cursor != '\0'; cursor += 1) {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        value = value * 10 + (*cursor - '0');
        if (value > high) {
            return 0;
        }
    }
    (void)code;
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int lex_beats(const char *token, int *out, const char **error) {
    if (!lex_integer(token, 1, 16, "ERR BAD_BEATS", out)) {
        *error = "ERR BAD_BEATS";
        return 0;
    }
    return 1;
}

int lex_filter(const TokenList *tokens, int start, Filter *out, const char **error) {
    int seen = 0;
    out->has_root = false;
    out->has_quality = false;
    out->has_min = false;
    out->has_max = false;
    out->has_limit = false;
    out->score_sort = false;
    out->min_beats = 1;
    out->max_beats = 16;
    for (int index = start; index < tokens->count; index += 1) {
        const char *token = tokens->tokens[index];
        const char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) {
            *error = "ERR BAD_FILTER";
            return 0;
        }
        char key[32];
        char value[MAX_TOKEN];
        size_t key_length = (size_t)(equals - token);
        if (key_length >= sizeof(key)) {
            *error = "ERR BAD_FILTER";
            return 0;
        }
        memcpy(key, token, key_length);
        key[key_length] = '\0';
        snprintf(value, sizeof(value), "%s", equals + 1);
        if (strcmp(key, "root") == 0) {
            if ((seen & 1) != 0 || !lex_root(value, &out->root, error)) {
                if ((seen & 1) != 0) *error = "ERR BAD_FILTER";
                return 0;
            }
            seen |= 1;
            out->has_root = true;
        } else if (strcmp(key, "quality") == 0) {
            if ((seen & 2) != 0 || !lex_quality(value, &out->quality, error)) {
                if ((seen & 2) != 0) *error = "ERR BAD_FILTER";
                return 0;
            }
            seen |= 2;
            out->has_quality = true;
        } else if (strcmp(key, "min_beats") == 0 || strcmp(key, "max_beats") == 0) {
            bool is_min = strcmp(key, "min_beats") == 0;
            int bound = 0;
            if (!lex_integer(value, 1, 16, "ERR BAD_FILTER", &bound)) {
                *error = "ERR BAD_FILTER";
                return 0;
            }
            int bit = is_min ? 4 : 8;
            if ((seen & bit) != 0) {
                *error = "ERR BAD_FILTER";
                return 0;
            }
            seen |= bit;
            if (is_min) {
                out->has_min = true;
                out->min_beats = bound;
            } else {
                out->has_max = true;
                out->max_beats = bound;
            }
        } else if (strcmp(key, "sort") == 0) {
            if ((seen & 16) != 0 || (strcmp(value, "id") != 0 && strcmp(value, "score") != 0)) {
                *error = "ERR BAD_FILTER";
                return 0;
            }
            seen |= 16;
            out->score_sort = strcmp(value, "score") == 0;
        } else if (strcmp(key, "limit") == 0) {
            int limit = 0;
            if ((seen & 32) != 0) {
                *error = "ERR BAD_FILTER";
                return 0;
            }
            if (!lex_integer(value, 1, 50, "ERR BAD_LIMIT", &limit)) {
                *error = "ERR BAD_LIMIT";
                return 0;
            }
            seen |= 32;
            out->has_limit = true;
            out->limit = limit;
        } else {
            *error = "ERR BAD_FILTER";
            return 0;
        }
    }
    if (out->min_beats > out->max_beats) {
        *error = "ERR BAD_FILTER";
        return 0;
    }
    return 1;
}
