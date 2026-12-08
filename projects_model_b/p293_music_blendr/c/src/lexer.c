#include "common.h"

static const char *required_keys(const char *command) {
    if (strcmp(command, "LOAD") == 0) return "id bpm gain beats";
    if (strcmp(command, "UPDATE") == 0) return "id bpm gain";
    if (strcmp(command, "REMOVE") == 0) return "id";
    if (strcmp(command, "BLEND") == 0) return "out a b fade shift";
    if (strcmp(command, "ROLLBACK") == 0) return "steps";
    if (strcmp(command, "INSPECT") == 0) return "id";
    if (strcmp(command, "LEADERBOARD") == 0) return "metric n";
    return NULL;
}

static bool has_key(const ParsedLine *line, const char *key) {
    for (int i = 0; i < line->count; ++i) {
        if (strcmp(line->keys[i], key) == 0) return true;
    }
    return false;
}

static bool keys_match(const ParsedLine *line, const char *spec) {
    char copy[96];
    snprintf(copy, sizeof(copy), "%s", spec);
    int expected = 0;
    char *key = strtok(copy, " ");
    while (key != NULL) {
        ++expected;
        if (!has_key(line, key)) return false;
        key = strtok(NULL, " ");
    }
    return expected == line->count;
}

bool lex_parse_line(const char *text, ParsedLine *out) {
    memset(out, 0, sizeof(*out));
    out->status = ST_OK;
    char work[1024];
    if (strlen(text) >= sizeof(work)) {
        out->status = ST_SYNTAX;
        return false;
    }
    snprintf(work, sizeof(work), "%s", text);
    char *token = strtok(work, " \t\r\n");
    if (token == NULL) return true;
    if (strlen(token) >= CMD_LEN) {
        out->status = ST_SYNTAX;
        return false;
    }
    snprintf(out->command, sizeof(out->command), "%s", token);
    if (strcmp(out->command, "EXIT") == 0 || strcmp(out->command, "QUIT") == 0) {
        token = strtok(NULL, " \t\r\n");
        if (token != NULL) out->status = ST_SYNTAX;
        else out->stop = true;
        return out->status == ST_OK;
    }
    const char *spec = required_keys(out->command);
    if (spec == NULL) {
        out->status = ST_SYNTAX;
        return false;
    }
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        if (out->count >= MAX_ARGS) {
            out->status = ST_SYNTAX;
            return false;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) {
            out->status = ST_SYNTAX;
            return false;
        }
        char key[KEY_LEN];
        char value[VAL_LEN];
        size_t key_len = (size_t)(equals - token);
        size_t value_len = strlen(equals + 1);
        if (key_len >= KEY_LEN || value_len >= VAL_LEN) {
            out->status = ST_SYNTAX;
            return false;
        }
        memcpy(key, token, key_len);
        key[key_len] = '\0';
        memcpy(value, equals + 1, value_len + 1);
        for (int i = 0; i < out->count; ++i) {
            if (strcmp(out->keys[i], key) == 0) {
                out->status = ST_SYNTAX;
                return false;
            }
        }
        snprintf(out->keys[out->count], KEY_LEN, "%s", key);
        snprintf(out->vals[out->count], VAL_LEN, "%s", value);
        ++out->count;
        token = strtok(NULL, " \t\r\n");
    }
    if (!keys_match(out, spec)) {
        out->status = ST_SYNTAX;
        return false;
    }
    return true;
}

const char *lex_arg(const ParsedLine *line, const char *key) {
    for (int i = 0; i < line->count; ++i) {
        if (strcmp(line->keys[i], key) == 0) return line->vals[i];
    }
    return NULL;
}

bool lex_valid_id(const char *value) {
    if (value == NULL) return false;
    size_t length = strlen(value);
    if (length < 1 || length > 16) return false;
    for (size_t i = 0; i < length; ++i) {
        char ch = value[i];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) return false;
    }
    return true;
}

bool lex_parse_int(const char *text, int64_t *out) {
    if (text == NULL || text[0] == '\0') return false;
    size_t index = 0;
    int64_t sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        index = 1;
    }
    size_t digits = strlen(text + index);
    if (digits < 1 || digits > 9) return false;
    int64_t value = 0;
    for (; text[index] != '\0'; ++index) {
        if (text[index] < '0' || text[index] > '9') return false;
        value = value * 10 + (text[index] - '0');
    }
    *out = value * sign;
    return true;
}

bool lex_int_arg(const ParsedLine *line, const char *key, int64_t low,
                 int64_t high, int64_t *out) {
    const char *value = lex_arg(line, key);
    if (value == NULL || !lex_parse_int(value, out)) return false;
    return *out >= low && *out <= high;
}
