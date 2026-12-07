#include "common.h"

const char *st_code(StatusCode code) {
    switch (code) {
        case ST_OK: return "OK";
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_EMPTY: return "EMPTY";
        case ST_RANGE: return "RANGE";
        case ST_UNKNOWN_CMD: return "UNKNOWN_CMD";
    }
    return "SYNTAX";
}

void lex_trim(char *text) {
    size_t len = strlen(text);
    size_t start = 0;
    while (start < len && isspace((unsigned char)text[start])) {
        start++;
    }
    size_t end = len;
    while (end > start && isspace((unsigned char)text[end - 1])) {
        end--;
    }
    if (start > 0) {
        memmove(text, text + start, end - start);
    }
    text[end - start] = '\0';
}

void lex_lower(char *text) {
    for (size_t i = 0; text[i] != '\0'; i++) {
        text[i] = (char)tolower((unsigned char)text[i]);
    }
}

bool lex_split_command(char *line, char **verb, char **tail) {
    lex_trim(line);
    if (line[0] == '\0') {
        return false;
    }
    char *gap = line;
    while (*gap != '\0' && !isspace((unsigned char)*gap)) {
        gap++;
    }
    if (*gap == '\0') {
        *verb = line;
        *tail = gap;
    } else {
        *gap = '\0';
        gap++;
        while (*gap != '\0' && isspace((unsigned char)*gap)) {
            gap++;
        }
        *verb = line;
        *tail = gap;
    }
    for (size_t i = 0; (*verb)[i] != '\0'; i++) {
        (*verb)[i] = (char)toupper((unsigned char)(*verb)[i]);
    }
    lex_trim(*tail);
    return true;
}

int lex_split_ws(char *text, TokenList *out) {
    lex_trim(text);
    out->count = 0;
    char *p = text;
    while (*p != '\0' && out->count < LEX_MAX_TOKENS) {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        out->items[out->count] = p;
        out->count++;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p++;
        }
        if (*p != '\0') {
            *p = '\0';
            p++;
        }
    }
    return out->count;
}

int lex_split_pipe(char *text, TokenList *out) {
    lex_trim(text);
    out->count = 0;
    if (strchr(text, '|') == NULL) {
        return -1;
    }
    char *start = text;
    while (start != NULL) {
        if (out->count >= LEX_MAX_TOKENS) {
            return -1;
        }
        char *bar = strchr(start, '|');
        if (bar != NULL) {
            *bar = '\0';
        }
        lex_trim(start);
        out->items[out->count] = start;
        out->count++;
        start = bar == NULL ? NULL : bar + 1;
    }
    return out->count;
}

StatusCode lex_i64(const char *text, int64_t low, int64_t high, int64_t *out) {
    char buffer[64];
    size_t len = strlen(text);
    if (len == 0 || len >= sizeof(buffer)) {
        return ST_BAD_ARG;
    }
    memcpy(buffer, text, len + 1);
    lex_trim(buffer);
    if (buffer[0] == '\0') {
        return ST_BAD_ARG;
    }
    size_t start = buffer[0] == '-' ? 1 : 0;
    if (start >= strlen(buffer)) {
        return ST_BAD_ARG;
    }
    for (size_t i = start; buffer[i] != '\0'; i++) {
        if (buffer[i] < '0' || buffer[i] > '9') {
            return ST_BAD_ARG;
        }
    }
    int64_t value = 0;
    for (size_t i = start; buffer[i] != '\0'; i++) {
        value = value * 10 + (int64_t)(buffer[i] - '0');
        if (value > 1000000000000LL) {
            return ST_RANGE;
        }
    }
    if (start == 1) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

bool lex_valid_id(const char *text) {
    size_t len = strlen(text);
    if (len == 0 || len > 64) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        char ch = text[i];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

int lex_keywords(const char *text, Book *book) {
    char buffer[256];
    size_t len = strlen(text);
    if (len >= sizeof(buffer)) {
        len = sizeof(buffer) - 1;
    }
    memcpy(buffer, text, len);
    buffer[len] = '\0';
    lex_trim(buffer);
    book->keyword_count = 0;
    if (buffer[0] == '\0' || strcmp(buffer, "-") == 0) {
        return 0;
    }
    char *start = buffer;
    while (start != NULL) {
        char *semi = strchr(start, ';');
        if (semi != NULL) {
            *semi = '\0';
        }
        lex_trim(start);
        lex_lower(start);
        if (start[0] != '\0') {
            bool seen = false;
            for (int i = 0; i < book->keyword_count; i++) {
                if (strcmp(book->keywords[i], start) == 0) {
                    seen = true;
                }
            }
            if (!seen && book->keyword_count < BOOK_MAX_KEYWORDS) {
                size_t klen = strlen(start);
                if (klen > KEYWORD_MAX_LEN) {
                    klen = KEYWORD_MAX_LEN;
                }
                memcpy(book->keywords[book->keyword_count], start, klen);
                book->keywords[book->keyword_count][klen] = '\0';
                book->keyword_count++;
            }
        }
        start = semi == NULL ? NULL : semi + 1;
    }
    return book->keyword_count;
}

bool lex_kv(char *token, char **key, char **value) {
    char *eq = strchr(token, '=');
    if (eq == NULL) {
        return false;
    }
    *eq = '\0';
    *key = token;
    *value = eq + 1;
    lex_trim(*key);
    lex_lower(*key);
    lex_trim(*value);
    return true;
}

bool lex_in_list(const char *value, const char *const *list, int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(value, list[i]) == 0) {
            return true;
        }
    }
    return false;
}

void lines_init(LineBuf *buf) {
    buf->lines = NULL;
    buf->len = 0;
    buf->cap = 0;
}

bool lines_push(LineBuf *buf, const char *text) {
    if (buf->len == buf->cap) {
        size_t next = buf->cap == 0 ? 8 : buf->cap * 2;
        char **grown = (char **)realloc(buf->lines, next * sizeof(char *));
        if (grown == NULL) {
            return false;
        }
        buf->lines = grown;
        buf->cap = next;
    }
    size_t len = strlen(text);
    char *copy = (char *)malloc(len + 1);
    if (copy == NULL) {
        return false;
    }
    memcpy(copy, text, len + 1);
    buf->lines[buf->len] = copy;
    buf->len++;
    return true;
}

void lines_pushf(LineBuf *buf, const char *fmt, ...) {
    char scratch[RENDER_MAX_LEN];
    va_list args;
    va_start(args, fmt);
    vsnprintf(scratch, sizeof(scratch), fmt, args);
    va_end(args);
    lines_push(buf, scratch);
}

void lines_free(LineBuf *buf) {
    for (size_t i = 0; i < buf->len; i++) {
        free(buf->lines[i]);
    }
    free(buf->lines);
    buf->lines = NULL;
    buf->len = 0;
    buf->cap = 0;
}
