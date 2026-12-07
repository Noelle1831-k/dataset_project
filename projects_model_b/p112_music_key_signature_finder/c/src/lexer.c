#include "common.h"

const char *lex_status_name(StatusCode status)
{
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_CONFLICT: return "CONFLICT";
        case ST_RANGE: return "RANGE";
        case ST_EMPTY: return "EMPTY";
        default: return "SYNTAX";
    }
}

static bool lex_field_name(const char *name)
{
    size_t len = strlen(name);
    size_t index;
    if (len == 0) return false;
    if (!islower((unsigned char)name[0]) && name[0] != '_') return false;
    for (index = 0; index < len; ++index) {
        char ch = name[index];
        if (!islower((unsigned char)ch) && ch != '_' && !isdigit((unsigned char)ch)) return false;
    }
    return true;
}

static bool lex_has_field(const LexLine *line, const char *name)
{
    int index;
    for (index = 0; index < line->count; ++index) {
        if (strcmp(line->names[index], name) == 0) return true;
    }
    return false;
}

StatusCode lex_tokenize(const char *raw, LexLine *line)
{
    char work[MAX_LINE];
    char token[MAX_TOKEN];
    char *cursor;
    char *start;
    size_t length;
    int fields = 0;
    line->present = false;
    line->count = 0;
    length = strlen(raw);
    if (length >= sizeof(work)) return ST_BAD_ARG;
    memcpy(work, raw, length + 1);
    cursor = work;
    while (*cursor && isspace((unsigned char)*cursor)) ++cursor;
    if (*cursor == '\0') return ST_OK;
    start = cursor;
    while (*cursor && !isspace((unsigned char)*cursor)) ++cursor;
    length = (size_t)(cursor - start);
    if (length == 0 || length >= sizeof(line->command)) return ST_SYNTAX;
    memcpy(line->command, start, length);
    line->command[length] = '\0';
    while (*cursor) {
        char *equals;
        char *name;
        char *value;
        while (*cursor && isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor == '\0') break;
        start = cursor;
        while (*cursor && !isspace((unsigned char)*cursor)) ++cursor;
        length = (size_t)(cursor - start);
        if (length >= sizeof(token) || fields >= MAX_FIELDS) return ST_SYNTAX;
        memcpy(token, start, length);
        token[length] = '\0';
        equals = strchr(token, '=');
        if (equals == NULL || equals == token || strchr(equals + 1, '=') != NULL) return ST_SYNTAX;
        *equals = '\0';
        name = token;
        value = equals + 1;
        if (!lex_field_name(name) || *value == '\0') return ST_SYNTAX;
        if (strlen(value) >= sizeof(line->values[0])) return ST_BAD_ARG;
        if (lex_has_field(line, name)) return ST_SYNTAX;
        strcpy(line->names[fields], name);
        strcpy(line->values[fields], value);
        ++fields;
        line->count = fields;
    }
    line->present = true;
    return ST_OK;
}

static bool lex_allowed(const char *name, const char *o1, const char *o2, const char *o3)
{
    return (o1 != NULL && strcmp(name, o1) == 0) ||
           (o2 != NULL && strcmp(name, o2) == 0) ||
           (o3 != NULL && strcmp(name, o3) == 0);
}

StatusCode lex_require(const LexLine *line, const char *r1, const char *r2,
                       const char *o1, const char *o2, const char *o3)
{
    int index;
    for (index = 0; index < line->count; ++index) {
        const char *name = line->names[index];
        if (!lex_allowed(name, r1, r2, NULL) && !lex_allowed(name, o1, o2, o3)) return ST_BAD_ARG;
    }
    if (r1 != NULL && !lex_has_field(line, r1)) return ST_BAD_ARG;
    if (r2 != NULL && !lex_has_field(line, r2)) return ST_BAD_ARG;
    return ST_OK;
}

const char *lex_value(const LexLine *line, const char *name)
{
    int index;
    for (index = 0; index < line->count; ++index) {
        if (strcmp(line->names[index], name) == 0) return line->values[index];
    }
    return NULL;
}

StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out)
{
    int64_t value = 0;
    const char *cursor;
    if (text == NULL || *text == '\0') return ST_BAD_ARG;
    for (cursor = text; *cursor; ++cursor) {
        if (*cursor < '0' || *cursor > '9') return ST_BAD_ARG;
        value = value * 10 + (int64_t)(*cursor - '0');
        if (value > high) return ST_BAD_ARG;
    }
    if (value < low) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

StatusCode lex_id(const char *text, char *out, size_t cap)
{
    size_t length;
    size_t index;
    if (text == NULL) return ST_BAD_ARG;
    length = strlen(text);
    if (length == 0 || length > MAX_ID || length >= cap) return ST_BAD_ARG;
    for (index = 0; index < length; ++index) {
        char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') return ST_BAD_ARG;
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}

StatusCode lex_mode(const char *text, char *out, size_t cap)
{
    size_t length;
    size_t index;
    if (text == NULL || cap < 8) return ST_BAD_ARG;
    length = strlen(text);
    if (length >= cap) return ST_BAD_ARG;
    for (index = 0; index < length; ++index) {
        out[index] = (char)tolower((unsigned char)text[index]);
    }
    out[length] = '\0';
    if (strcmp(out, "major") != 0 && strcmp(out, "minor") != 0) return ST_BAD_ARG;
    return ST_OK;
}

static int lex_letter_pc(char letter, bool *ok)
{
    *ok = true;
    switch (letter) {
        case 'C': return 0;
        case 'D': return 2;
        case 'E': return 4;
        case 'F': return 5;
        case 'G': return 7;
        case 'A': return 9;
        case 'B': return 11;
        default: *ok = false; return 0;
    }
}

static StatusCode lex_pitch(const char *text, bool allow_octave, int *out)
{
    size_t length;
    size_t pos = 1;
    char accidental = '\0';
    bool ok = false;
    int pc;
    if (text == NULL || *text == '\0') return ST_BAD_ARG;
    length = strlen(text);
    pc = lex_letter_pc(text[0], &ok);
    if (!ok) return ST_BAD_ARG;
    if (pos < length && (text[pos] == '#' || text[pos] == 'b')) {
        accidental = text[pos];
        ++pos;
    }
    if (allow_octave && pos < length) {
        if (pos != length - 1 || text[pos] < '0' || text[pos] > '8') return ST_BAD_ARG;
        ++pos;
    }
    if (pos != length) return ST_BAD_ARG;
    if (accidental == '#') pc += 1;
    if (accidental == 'b') pc -= 1;
    *out = (pc + 12) % 12;
    return ST_OK;
}

StatusCode lex_tonic(const char *text, int *out)
{
    return lex_pitch(text, false, out);
}

StatusCode lex_notes(const char *text, int *values, int *count)
{
    const char *cursor = text;
    char piece[32];
    *count = 0;
    if (text == NULL || *text == '\0') return ST_BAD_ARG;
    while (true) {
        const char *comma = strchr(cursor, ',');
        size_t length = comma == NULL ? strlen(cursor) : (size_t)(comma - cursor);
        int pc;
        if (length == 0 || length >= sizeof(piece) || *count >= MAX_NOTES) return ST_BAD_ARG;
        memcpy(piece, cursor, length);
        piece[length] = '\0';
        if (lex_pitch(piece, true, &pc) != ST_OK) return ST_BAD_ARG;
        values[*count] = pc;
        ++(*count);
        if (comma == NULL) break;
        cursor = comma + 1;
    }
    return ST_OK;
}
