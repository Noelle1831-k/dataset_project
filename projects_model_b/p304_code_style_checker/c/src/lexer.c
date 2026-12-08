#include "common.h"

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN]) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        size_t length = (size_t)(cursor - start);
        if (length >= MAX_TOKEN) {
            length = MAX_TOKEN - 1;
        }
        memcpy(tokens[count], start, length);
        tokens[count][length] = '\0';
        count++;
        if (count >= MAX_TOKENS) {
            break;
        }
    }
    return count;
}

DecodedInt lex_decode_int(const char *token, int64_t low, int64_t high) {
    DecodedInt result = {0, NULL};
    const char *cursor = token;
    bool negative = false;
    if (*cursor == '-') {
        negative = true;
        cursor++;
    }
    if (*cursor == '\0') {
        result.error = "BAD_INT";
        return result;
    }
    int64_t value = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            result.error = "BAD_INT";
            return result;
        }
        value = value * 10 + (*cursor - '0');
        if (value > 1000000000000LL) {
            value = 1000000000000LL;
        }
        cursor++;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        result.error = "BAD_RANGE";
        return result;
    }
    result.value = value;
    return result;
}

DecodedText lex_decode_id(const char *token) {
    DecodedText result;
    memset(&result, 0, sizeof(result));
    size_t length = strlen(token);
    if (length < 2 || length > 7 || token[0] != 'F') {
        result.error = "BAD_ID";
        return result;
    }
    for (size_t index = 1; index < length; index++) {
        if (!isdigit((unsigned char)token[index])) {
            result.error = "BAD_ID";
            return result;
        }
    }
    snprintf(result.value, sizeof(result.value), "%s", token);
    return result;
}

DecodedText lex_decode_lang(const char *token) {
    DecodedText result;
    memset(&result, 0, sizeof(result));
    lex_upper(result.value, token, sizeof(result.value));
    if (strcmp(result.value, "PY") != 0 && strcmp(result.value, "JS") != 0
        && strcmp(result.value, "CPP") != 0 && strcmp(result.value, "C") != 0) {
        result.error = "BAD_LANGUAGE";
    }
    return result;
}

DecodedText lex_decode_path(const char *token) {
    DecodedText result;
    memset(&result, 0, sizeof(result));
    size_t length = strlen(token);
    if (length == 0 || length > 120 || token[0] == '/' || token[length - 1] == '/'
        || strstr(token, "//") != NULL) {
        result.error = "BAD_PATH";
        return result;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = token[index];
        if (!isalnum((unsigned char)ch) && ch != '/' && ch != '.' && ch != '_' && ch != '-') {
            result.error = "BAD_PATH";
            return result;
        }
    }
    snprintf(result.value, sizeof(result.value), "%s", token);
    return result;
}

PairResult lex_parse_pairs(int token_count, char tokens[][MAX_TOKEN], int start) {
    PairResult result;
    memset(&result, 0, sizeof(result));
    for (int index = start; index < token_count; index++) {
        const char *marker = strchr(tokens[index], '=');
        if (marker == NULL || result.count >= PAIR_CAP) {
            result.error = "SYNTAX";
            return result;
        }
        size_t key_length = (size_t)(marker - tokens[index]);
        if (key_length == 0 || marker[1] == '\0') {
            result.error = "SYNTAX";
            return result;
        }
        char key[32];
        size_t copy_length = key_length < sizeof(key) - 1 ? key_length : sizeof(key) - 1;
        memcpy(key, tokens[index], copy_length);
        key[copy_length] = '\0';
        lex_lower(key, key, sizeof(key));
        for (int prior = 0; prior < result.count; prior++) {
            if (strcmp(result.items[prior].key, key) == 0) {
                result.error = "SYNTAX";
                return result;
            }
        }
        Pair *item = &result.items[result.count];
        snprintf(item->key, sizeof(item->key), "%s", key);
        snprintf(item->value, sizeof(item->value), "%s", marker + 1);
        result.count++;
    }
    return result;
}

bool lex_pair_has(const PairResult *parsed, const char *key) {
    for (int index = 0; index < parsed->count; index++) {
        if (strcmp(parsed->items[index].key, key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_pair_get(const PairResult *parsed, const char *key) {
    for (int index = 0; index < parsed->count; index++) {
        if (strcmp(parsed->items[index].key, key) == 0) {
            return parsed->items[index].value;
        }
    }
    return "";
}

void lex_upper(char *dst, const char *src, size_t cap) {
    size_t index = 0;
    while (src[index] != '\0' && index + 1 < cap) {
        dst[index] = (char)toupper((unsigned char)src[index]);
        index++;
    }
    dst[index] = '\0';
}

void lex_lower(char *dst, const char *src, size_t cap) {
    size_t index = 0;
    while (src[index] != '\0' && index + 1 < cap) {
        dst[index] = (char)tolower((unsigned char)src[index]);
        index++;
    }
    dst[index] = '\0';
}
