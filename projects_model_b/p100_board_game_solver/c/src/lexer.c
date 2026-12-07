#include "common.h"

static bool key_is_valid(const char *key)
{
    size_t index;
    size_t length = strlen(key);

    if (length == 0 || !islower((unsigned char)key[0])) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        char ch = key[index];
        if (!islower((unsigned char)ch) && !isdigit((unsigned char)ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

static void uppercase_copy(char *out, size_t capacity, const char *text)
{
    size_t index;
    for (index = 0; text[index] != '\0' && index + 1 < capacity; ++index) {
        out[index] = (char)toupper((unsigned char)text[index]);
    }
    out[index] = '\0';
}

void res_init(Response *response)
{
    response->err = NULL;
    response->count = 0;
}

void res_error(Response *response, const char *code)
{
    response->err = code;
    response->count = 0;
}

bool res_add(Response *response, const char *format, ...)
{
    va_list args;
    if (response->count >= MAX_RESPONSE_LINES) {
        return false;
    }
    va_start(args, format);
    vsnprintf(response->lines[response->count], RESPONSE_LINE_CAP, format, args);
    va_end(args);
    response->count += 1;
    return true;
}

void lex_parse_line(const char *line, Parsed *out)
{
    const char *cursor = line;
    char tokens[16][64];
    int count = 0;
    int index;

    memset(out, 0, sizeof(*out));
    while (*cursor != '\0') {
        int length = 0;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (count < 16 && length < 63) {
                tokens[count][length] = *cursor;
                ++length;
            }
            ++cursor;
        }
        if (count < 16) {
            tokens[count][length] = '\0';
            ++count;
        }
    }
    if (count == 0) {
        out->blank = true;
        return;
    }
    uppercase_copy(out->command, sizeof(out->command), tokens[0]);
    for (index = 1; index < count; ++index) {
        char *equals = strchr(tokens[index], '=');
        char key[16];
        size_t key_len;
        if (equals == NULL || strchr(equals + 1, '=') != NULL ||
            equals == tokens[index] || equals[1] == '\0') {
            out->err = "SYNTAX";
            return;
        }
        key_len = (size_t)(equals - tokens[index]);
        if (key_len >= sizeof(key)) {
            out->err = "SYNTAX";
            return;
        }
        for (size_t offset = 0; offset < key_len; ++offset) {
            key[offset] = (char)tolower((unsigned char)tokens[index][offset]);
        }
        key[key_len] = '\0';
        if (!key_is_valid(key) || out->arg_count >= MAX_ARGS) {
            out->err = "SYNTAX";
            return;
        }
        for (int prior = 0; prior < out->arg_count; ++prior) {
            if (strcmp(out->keys[prior], key) == 0) {
                out->err = "SYNTAX";
                return;
            }
        }
        memcpy(out->keys[out->arg_count], key, key_len + 1);
        snprintf(out->values[out->arg_count], sizeof(out->values[0]), "%s", equals + 1);
        out->arg_count += 1;
    }
}

bool lex_has(const Parsed *parsed, const char *key)
{
    int index;
    for (index = 0; index < parsed->arg_count; ++index) {
        if (strcmp(parsed->keys[index], key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_get(const Parsed *parsed, const char *key)
{
    int index;
    for (index = 0; index < parsed->arg_count; ++index) {
        if (strcmp(parsed->keys[index], key) == 0) {
            return parsed->values[index];
        }
    }
    return NULL;
}

bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out)
{
    char *end = NULL;
    long long value;
    if (text == NULL || text[0] == '\0' || strlen(text) > 24) {
        return false;
    }
    value = strtoll(text, &end, 10);
    if (end == text || *end != '\0' || value < low || value > high) {
        return false;
    }
    *out = (int64_t)value;
    return true;
}

bool lex_parse_word(const char *text, char *out, size_t capacity)
{
    size_t index;
    size_t length = text == NULL ? 0 : strlen(text);
    if (length == 0 || length > 8 || capacity <= length) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_') {
            return false;
        }
    }
    uppercase_copy(out, capacity, text);
    return true;
}

bool lex_parse_team(const char *text, char *out, size_t capacity)
{
    char upper[TEAM_CAP];
    if (text == NULL) {
        return false;
    }
    uppercase_copy(upper, sizeof(upper), text);
    if (strcmp(upper, "RED") != 0 && strcmp(upper, "BLUE") != 0) {
        return false;
    }
    snprintf(out, capacity, "%s", upper);
    return true;
}

const char *lex_check_required(const Parsed *parsed, const char *const *keys,
                               size_t count)
{
    size_t index;
    for (index = 0; index < count; ++index) {
        if (!lex_has(parsed, keys[index])) {
            return "ARG";
        }
    }
    return NULL;
}

const char *lex_check_allowed(const Parsed *parsed, const char *const *keys,
                              size_t count)
{
    int arg;
    for (arg = 0; arg < parsed->arg_count; ++arg) {
        size_t index;
        bool known = false;
        for (index = 0; index < count; ++index) {
            if (strcmp(parsed->keys[arg], keys[index]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return "ARG";
        }
    }
    return NULL;
}
