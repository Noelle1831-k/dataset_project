#include "common.h"

void out_init(Out *out) {
    out->text[0] = '\0';
    out->length = 0;
}

void out_add(Out *out, const char *format, ...) {
    va_list args;
    va_start(args, format);
    int written = vsnprintf(out->text + out->length, TOWN_OUT_SIZE - out->length,
                            format, args);
    va_end(args);
    if (written < 0) {
        return;
    }
    size_t remaining = TOWN_OUT_SIZE - out->length - 1;
    size_t added = (size_t)written < remaining ? (size_t)written : remaining;
    out->length += added;
}

const char *pairs_get(const Pairs *pairs, const char *name) {
    for (int index = 0; index < pairs->count; index++) {
        if (strcmp(pairs->keys[index], name) == 0) {
            return pairs->values[index];
        }
    }
    return NULL;
}

bool lex_split(char *raw, Line *line) {
    line->command[0] = '\0';
    line->token_count = 0;
    char *token = strtok(raw, " \t\r\n");
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length >= sizeof(line->command)) {
        length = sizeof(line->command) - 1;
    }
    for (size_t index = 0; index < length; index++) {
        line->command[index] = (char)toupper((unsigned char)token[index]);
    }
    line->command[length] = '\0';
    token = strtok(NULL, " \t\r\n");
    while (token != NULL && line->token_count < TOWN_MAX_TOKENS) {
        line->tokens[line->token_count++] = token;
        token = strtok(NULL, " \t\r\n");
    }
    return true;
}

bool lex_pairs(const Line *line, Pairs *pairs) {
    pairs->count = 0;
    for (int index = 0; index < line->token_count; index++) {
        const char *token = line->tokens[index];
        const char *cut = strchr(token, '=');
        if (cut == NULL || cut == token || cut[1] == '\0') {
            return false;
        }
        size_t key_length = (size_t)(cut - token);
        if (key_length >= 16) {
            return false;
        }
        for (size_t offset = 0; offset < key_length; offset++) {
            if (!isalpha((unsigned char)token[offset])) {
                return false;
            }
        }
        if (pairs->count >= TOWN_MAX_PAIRS) {
            return false;
        }
        for (size_t offset = 0; offset < key_length; offset++) {
            pairs->keys[pairs->count][offset] =
                (char)tolower((unsigned char)token[offset]);
        }
        pairs->keys[pairs->count][key_length] = '\0';
        for (int prior = 0; prior < pairs->count; prior++) {
            if (strcmp(pairs->keys[prior], pairs->keys[pairs->count]) == 0) {
                return false;
            }
        }
        const char *value = cut + 1;
        if (strlen(value) >= sizeof(pairs->values[0])) {
            return false;
        }
        strcpy(pairs->values[pairs->count], value);
        pairs->count++;
    }
    return true;
}

bool lex_int(const char *text, i64 *value) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    size_t length = strlen(text);
    if (start == length || length - start > 12) {
        return false;
    }
    i64 parsed = 0;
    for (size_t index = start; index < length; index++) {
        if (!isdigit((unsigned char)text[index])) {
            return false;
        }
        parsed = parsed * 10 + (text[index] - '0');
    }
    *value = start == 1 ? -parsed : parsed;
    return true;
}

bool lex_id(const char *text, char *out, size_t capacity) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length >= capacity || length > 12) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_') {
            return false;
        }
    }
    memcpy(out, text, length + 1);
    return true;
}

void lex_lower(const char *text, char *out, size_t capacity) {
    size_t length = strlen(text);
    if (length >= capacity) {
        length = capacity - 1;
    }
    for (size_t index = 0; index < length; index++) {
        out[index] = (char)tolower((unsigned char)text[index]);
    }
    out[length] = '\0';
}

bool lex_type(const char *text, char *out, size_t capacity) {
    char lower[TOWN_TYPE_SIZE];
    lex_lower(text == NULL ? "" : text, lower, sizeof(lower));
    if (strcmp(lower, "shop") != 0 && strcmp(lower, "tavern") != 0 &&
        strcmp(lower, "tower") != 0 && strcmp(lower, "park") != 0 &&
        strcmp(lower, "shrine") != 0) {
        return false;
    }
    if (strlen(lower) >= capacity) {
        return false;
    }
    strcpy(out, lower);
    return true;
}

bool lex_extra(const Pairs *pairs, const char *const *allowed, int count, Out *out) {
    for (int index = 0; index < pairs->count; index++) {
        bool found = false;
        for (int check = 0; check < count; check++) {
            if (strcmp(pairs->keys[index], allowed[check]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            out_add(out, "ERR UNKNOWN_ARG key=%s\n", pairs->keys[index]);
            return false;
        }
    }
    return true;
}
