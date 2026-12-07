#include "common.h"

static bool is_letter(char ch)
{
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static bool is_digit(char ch)
{
    return ch >= '0' && ch <= '9';
}

static char lower_char(char ch)
{
    return (ch >= 'A' && ch <= 'Z') ? (char)(ch + 32) : ch;
}

void lines_init(LineList *list)
{
    list->items = NULL;
    list->count = 0;
    list->cap = 0;
}

void lines_push(LineList *list, const char *text)
{
    if (list->count == list->cap) {
        int next = list->cap == 0 ? 8 : list->cap * 2;
        char **grown = (char **)realloc(list->items, (size_t)next * sizeof(char *));
        if (grown == NULL) {
            return;
        }
        list->items = grown;
        list->cap = next;
    }
    char *copy = (char *)malloc(strlen(text) + 1);
    if (copy == NULL) {
        return;
    }
    strcpy(copy, text);
    list->items[list->count++] = copy;
}

void lines_pushf(LineList *list, const char *fmt, ...)
{
    va_list ap;
    va_list probe;
    va_start(ap, fmt);
    va_copy(probe, ap);
    int size = vsnprintf(NULL, 0, fmt, probe);
    va_end(probe);
    if (size < 0) {
        va_end(ap);
        return;
    }
    char *text = (char *)malloc((size_t)size + 1);
    if (text == NULL) {
        va_end(ap);
        return;
    }
    vsnprintf(text, (size_t)size + 1, fmt, ap);
    va_end(ap);
    lines_push(list, text);
    free(text);
}

void lines_free(LineList *list)
{
    for (int i = 0; i < list->count; ++i) {
        free(list->items[i]);
    }
    free(list->items);
    lines_init(list);
}

const char *status_name(StatusCode status)
{
    switch (status) {
    case ST_OK: return "OK";
    case ST_BAD_ARG: return "ARG";
    case ST_SYNTAX: return "SYNTAX";
    case ST_RANGE: return "RANGE";
    case ST_STATE: return "STATE";
    case ST_CONFLICT: return "CONFLICT";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_RESOURCE: return "RESOURCE";
    case ST_EMPTY: return "EMPTY";
    default: return "UNKNOWN";
    }
}

StatusCode lex_parse_int(const char *text, int64_t *out)
{
    size_t len = strlen(text);
    if (len == 0 || len > 24) {
        return ST_SYNTAX;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == len) {
        return ST_SYNTAX;
    }
    if (len - start > 18) {
        return ST_RANGE;
    }
    int64_t value = 0;
    for (size_t i = start; i < len; ++i) {
        if (!is_digit(text[i])) {
            return ST_SYNTAX;
        }
        value = value * 10 + (text[i] - '0');
    }
    if (start == 1) {
        value = -value;
    }
    if (value < -INT_LIMIT || value > INT_LIMIT) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_word(const char *text, char *out, size_t cap)
{
    size_t len = strlen(text);
    if (len == 0 || len > MAX_TOKEN || len >= cap) {
        return ST_SYNTAX;
    }
    for (size_t i = 0; i < len; ++i) {
        char ch = text[i];
        if (!is_letter(ch) && !is_digit(ch) && ch != '_') {
            return ST_SYNTAX;
        }
    }
    for (size_t i = 0; i < len; ++i) {
        out[i] = lower_char(text[i]);
    }
    out[len] = '\0';
    return ST_OK;
}

bool args_has(const Args *args, const char *key)
{
    for (int i = 0; i < args->count; ++i) {
        if (strcmp(args->items[i].key, key) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode args_int(const Args *args, const char *key, int64_t *out)
{
    if (!args_has(args, key)) {
        return ST_BAD_ARG;
    }
    for (int i = 0; i < args->count; ++i) {
        if (strcmp(args->items[i].key, key) == 0) {
            return lex_parse_int(args->items[i].val, out);
        }
    }
    return ST_BAD_ARG;
}

StatusCode args_int_opt(const Args *args, const char *key, int64_t fallback, int64_t *out)
{
    if (!args_has(args, key)) {
        *out = fallback;
        return ST_OK;
    }
    return args_int(args, key, out);
}

StatusCode args_word(const Args *args, const char *key, char *out, size_t cap)
{
    if (!args_has(args, key)) {
        return ST_BAD_ARG;
    }
    for (int i = 0; i < args->count; ++i) {
        if (strcmp(args->items[i].key, key) == 0) {
            return lex_parse_word(args->items[i].val, out, cap);
        }
    }
    return ST_BAD_ARG;
}

StatusCode args_only(const Args *args, const char *const *allowed, int count)
{
    for (int i = 0; i < args->count; ++i) {
        bool found = false;
        for (int j = 0; j < count; ++j) {
            if (strcmp(args->items[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_parse_line(const char *line, ParsedLine *out)
{
    memset(out, 0, sizeof(*out));
    size_t len = strlen(line);
    if (len > MAX_LINE) {
        return ST_SYNTAX;
    }
    const char *start = line;
    while (*start == ' ' || *start == '\t' || *start == '\r' || *start == '\n') {
        ++start;
    }
    if (*start == '\0') {
        out->blank = true;
        return ST_OK;
    }
    const char *end = line + len;
    while (end > start && (*end == '\0' || *end == ' ' || *end == '\t'
                           || *end == '\r' || *end == '\n')) {
        --end;
    }
    size_t trimmed = (size_t)(end - start) + 1;
    char work[MAX_LINE + 1];
    memcpy(work, start, trimmed);
    work[trimmed] = '\0';
    char *token = strtok(work, " \t");
    if (token == NULL) {
        out->blank = true;
        return ST_OK;
    }
    size_t clen = strlen(token);
    if (clen > MAX_TOKEN) {
        return ST_SYNTAX;
    }
    for (size_t i = 0; i < clen; ++i) {
        char ch = token[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        if (ch < 'A' || ch > 'Z') {
            return ST_SYNTAX;
        }
        out->command[i] = ch;
    }
    out->command[clen] = '\0';
    while ((token = strtok(NULL, " \t")) != NULL) {
        if (strlen(token) > MAX_TOKEN || out->args.count >= MAX_ARGS) {
            return ST_SYNTAX;
        }
        char *eq = strchr(token, '=');
        if (eq == NULL || strchr(eq + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        *eq = '\0';
        const char *key = token;
        const char *val = eq + 1;
        size_t klen = strlen(key);
        size_t vlen = strlen(val);
        if (klen == 0 || vlen == 0 || klen > MAX_TOKEN) {
            return ST_SYNTAX;
        }
        for (size_t i = 0; i < klen; ++i) {
            if (!is_letter(key[i]) && key[i] != '_') {
                return ST_SYNTAX;
            }
        }
        if (args_has(&out->args, key)) {
            return ST_BAD_ARG;
        }
        Arg *slot = &out->args.items[out->args.count];
        for (size_t i = 0; i < klen; ++i) {
            slot->key[i] = lower_char(key[i]);
        }
        slot->key[klen] = '\0';
        memcpy(slot->val, val, vlen + 1);
        out->args.count += 1;
    }
    return ST_OK;
}
