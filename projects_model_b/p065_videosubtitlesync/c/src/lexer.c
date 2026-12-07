#include "common.h"

static bool key_ok(const char *text, size_t length) {
    if (length < 1 || length > MAX_KEY) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        unsigned char ch = (unsigned char)text[index];
        if (!(islower(ch) || isdigit(ch) || text[index] == '_')) {
            return false;
        }
    }
    return true;
}

void lex_parse(const char *line, ParseResult *out) {
    memset(out, 0, sizeof(*out));
    out->ok = true;
    const char *starts[18];
    size_t lengths[18];
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (count < 18) {
            starts[count] = start;
            lengths[count] = (size_t)(cursor - start);
        }
        count += 1;
    }
    if (count == 0) {
        out->blank = true;
        return;
    }
    if (count > 17) {
        out->ok = false;
        out->error = "SYNTAX";
        return;
    }
    size_t command_length = lengths[0];
    if (command_length < 1 || command_length >= MAX_COMMAND) {
        out->ok = false;
        out->error = "SYNTAX";
        return;
    }
    for (size_t index = 0; index < command_length; index += 1) {
        if (!isupper((unsigned char)starts[0][index])) {
            out->ok = false;
            out->error = "SYNTAX";
            return;
        }
    }
    memcpy(out->command, starts[0], command_length);
    out->command[command_length] = '\0';
    for (int item = 1; item < count; item += 1) {
        const char *raw = starts[item];
        size_t raw_length = lengths[item];
        const char *split = memchr(raw, '=', raw_length);
        if (split == NULL || memchr(split + 1, '=', raw_length - (size_t)(split - raw) - 1) != NULL) {
            out->ok = false;
            out->error = "SYNTAX";
            return;
        }
        size_t key_length = (size_t)(split - raw);
        size_t value_length = raw_length - key_length - 1;
        if (!key_ok(raw, key_length) || value_length == 0) {
            out->ok = false;
            out->error = "SYNTAX";
            return;
        }
        if (raw_length > MAX_VALUE) {
            out->ok = false;
            out->error = "RANGE";
            return;
        }
        for (int prior = 0; prior < out->pair_count; prior += 1) {
            if (strlen(out->pairs[prior].key) == key_length
                && memcmp(out->pairs[prior].key, raw, key_length) == 0) {
                out->ok = false;
                out->error = "DUP_ARG";
                return;
            }
        }
        Pair *pair = &out->pairs[out->pair_count];
        memcpy(pair->key, raw, key_length);
        pair->key[key_length] = '\0';
        memcpy(pair->value, split + 1, value_length);
        pair->value[value_length] = '\0';
        out->pair_count += 1;
    }
}

IntResult lex_int(const char *text, int64_t low, int64_t high) {
    IntResult result;
    result.ok = false;
    result.value = 0;
    result.error = NULL;
    if (text == NULL || text[0] == '\0') {
        result.error = "TYPE";
        return result;
    }
    size_t length = strlen(text);
    size_t start = 0;
    int64_t sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= length) {
        result.error = "TYPE";
        return result;
    }
    for (size_t index = start; index < length; index += 1) {
        if (!isdigit((unsigned char)text[index])) {
            result.error = "TYPE";
            return result;
        }
    }
    if (length - start > 12) {
        result.error = "RANGE";
        return result;
    }
    int64_t value = 0;
    for (size_t index = start; index < length; index += 1) {
        value = value * 10 + (int64_t)(text[index] - '0');
    }
    value *= sign;
    if (value < low || value > high) {
        result.error = "RANGE";
        return result;
    }
    result.ok = true;
    result.value = value;
    return result;
}

TextResult lex_id(const char *text) {
    TextResult result;
    result.ok = false;
    result.value = NULL;
    result.error = NULL;
    size_t length = strlen(text);
    if (length < 1 || length > MAX_ID) {
        result.error = "TYPE";
        return result;
    }
    for (size_t index = 0; index < length; index += 1) {
        unsigned char ch = (unsigned char)text[index];
        if (!(isalnum(ch) || text[index] == '_' || text[index] == '-')) {
            result.error = "TYPE";
            return result;
        }
    }
    result.ok = true;
    result.value = text;
    return result;
}

TextResult lex_lang(const char *text) {
    TextResult result;
    result.ok = false;
    result.value = NULL;
    result.error = NULL;
    size_t length = strlen(text);
    if (length < 2 || length > MAX_LANG) {
        result.error = "TYPE";
        return result;
    }
    for (size_t index = 0; index < length; index += 1) {
        if (text[index] < 'a' || text[index] > 'z') {
            result.error = "TYPE";
            return result;
        }
    }
    result.ok = true;
    result.value = text;
    return result;
}
