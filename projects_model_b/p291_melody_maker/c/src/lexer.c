#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_EXISTS: return "EXISTS";
        case ST_INDEX: return "INDEX";
        case ST_LIMIT: return "LIMIT";
        case ST_CMD: return "CMD";
        default: return "OK";
    }
}

static bool lex_is_key(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || !isalpha((unsigned char)text[0])) return false;
    for (size_t index = 1; index < length; ++index) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_') return false;
    }
    return true;
}

StatusCode lex_split(const char *line, ParsedLine *out) {
    char work[512];
    size_t length = strlen(line);
    if (length >= sizeof(work)) return ST_BAD_ARG;
    memcpy(work, line, length + 1);
    out->nargs = 0;
    out->command[0] = '\0';
    size_t position = 0;
    while (work[position] != '\0' && isspace((unsigned char)work[position])) position++;
    size_t start = position;
    while (work[position] != '\0' && !isspace((unsigned char)work[position])) position++;
    size_t command_length = position - start;
    if (command_length == 0 || command_length >= sizeof(out->command)) return ST_SYNTAX;
    for (size_t index = 0; index < command_length; ++index) {
        char ch = work[start + index];
        if (!isalpha((unsigned char)ch)) return ST_SYNTAX;
        out->command[index] = (char)toupper((unsigned char)ch);
    }
    out->command[command_length] = '\0';
    while (work[position] != '\0') {
        while (work[position] != '\0' && isspace((unsigned char)work[position])) position++;
        if (work[position] == '\0') break;
        start = position;
        while (work[position] != '\0' && !isspace((unsigned char)work[position])) position++;
        size_t token_length = position - start;
        if (token_length == 0) continue;
        bool at_end = work[position] == '\0';
        work[start + token_length] = '\0';
        if (!at_end) position += 1;
        char *token = &work[start];
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') return ST_SYNTAX;
        if (out->nargs >= MAX_ARGS) return ST_BAD_ARG;
        *equals = '\0';
        if (!lex_is_key(token) || strlen(token) >= sizeof(out->args[0].key)) {
            return ST_SYNTAX;
        }
        if (strlen(equals + 1) >= sizeof(out->args[0].value)) return ST_BAD_ARG;
        Arg *arg = &out->args[out->nargs];
        memcpy(arg->key, token, strlen(token) + 1);
        for (size_t index = 0; arg->key[index] != '\0'; ++index) {
            arg->key[index] = (char)tolower((unsigned char)arg->key[index]);
        }
        memcpy(arg->value, equals + 1, strlen(equals + 1) + 1);
        for (int index = 0; index < out->nargs; ++index) {
            if (strcmp(out->args[index].key, arg->key) == 0) return ST_SYNTAX;
        }
        out->nargs += 1;
    }
    return ST_OK;
}

const char *lex_value(const ParsedLine *line, const char *key) {
    for (int index = 0; index < line->nargs; ++index) {
        if (strcmp(line->args[index].key, key) == 0) return line->args[index].value;
    }
    return NULL;
}

bool lex_has(const ParsedLine *line, const char *key) {
    return lex_value(line, key) != NULL;
}

StatusCode lex_parse_id(const ParsedLine *line, char *out, size_t cap) {
    const char *text = lex_value(line, "id");
    if (text == NULL) return ST_SYNTAX;
    size_t length = strlen(text);
    if (length == 0 || length >= cap || !isalpha((unsigned char)text[0])) {
        return length >= cap ? ST_BAD_ARG : ST_SYNTAX;
    }
    for (size_t index = 0; index < length; ++index) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_') return ST_SYNTAX;
    }
    if (strstr(text, "__") != NULL) return ST_SYNTAX;
    memcpy(out, text, length + 1);
    return ST_OK;
}

StatusCode lex_parse_int(const ParsedLine *line, const char *key, bool required,
                         int64_t fallback, int64_t low, int64_t high,
                         int64_t *out) {
    const char *text = lex_value(line, key);
    if (text == NULL) {
        if (required) return ST_SYNTAX;
        *out = fallback;
        return ST_OK;
    }
    if (text[0] == '\0') return ST_SYNTAX;
    int64_t value = 0;
    for (size_t index = 0; text[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)text[index])) return ST_SYNTAX;
        int digit = text[index] - '0';
        if (value > INT64_C(900000000000000)) return ST_BAD_ARG;
        value = value * 10 + digit;
    }
    if (value < low || value > high) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

int lex_note_midi(const char *text, int *midi, char *canonical, size_t cap) {
    size_t length = strlen(text);
    if (length < 2 || length > 3) return 0;
    char letter = (char)toupper((unsigned char)text[0]);
    if (letter < 'A' || letter > 'G') return 0;
    bool sharp = length == 3;
    if (sharp && text[1] != '#') return 0;
    char octave_char = text[length - 1];
    if (!isdigit((unsigned char)octave_char)) return 0;
    int octave = octave_char - '0';
    static const int base[7] = {9, 11, 0, 2, 4, 5, 7};
    int pitch_class = base[letter - 'A'] + (sharp ? 1 : 0);
    int value = (octave + 1) * 12 + pitch_class;
    if (value < 0 || value > 127) return 0;
    char local[NOTE_CAP];
    size_t used = 0;
    local[used++] = letter;
    if (sharp) local[used++] = '#';
    local[used++] = octave_char;
    local[used] = '\0';
    if (used >= cap) return 0;
    memcpy(canonical, local, used + 1);
    *midi = value;
    return 1;
}
