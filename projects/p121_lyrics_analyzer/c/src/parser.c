#include "app.h"

int split_fields(char *line, char **fields, int max_fields) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_fields) {
            break;
        }
        fields[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

int parse_int_strict(const char *text, long *out) {
    size_t start = 0;
    size_t index;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (text[start] == '\0') {
        return 0;
    }
    for (index = start; text[index] != '\0'; index++) {
        if (text[index] < '0' || text[index] > '9') {
            return 0;
        }
    }
    *out = strtol(text, NULL, 10);
    return 1;
}

int parse_nonneg(const char *text, long *out) {
    long value = 0;
    if (!parse_int_strict(text, &value)) {
        return 0;
    }
    if (value < 0) {
        return 0;
    }
    *out = value;
    return 1;
}

int valid_id(const char *text) {
    size_t index;
    size_t length;
    if (text == NULL) {
        return 0;
    }
    length = strlen(text);
    if (length == 0 || length > MAX_ID) {
        return 0;
    }
    if (!isalpha((unsigned char)text[0]) || (unsigned char)text[0] > 127) {
        return 0;
    }
    for (index = 0; index < length; index++) {
        char ch = text[index];
        if (isalnum((unsigned char)ch) && (unsigned char)ch < 128) {
            continue;
        }
        if (ch == '_') {
            continue;
        }
        return 0;
    }
    return 1;
}

void normalize_word(const char *token, char *out, int cap) {
    int used = 0;
    size_t index;
    for (index = 0; token[index] != '\0'; index++) {
        char ch = token[index];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch + 32);
        }
        if ((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '\'') {
            if (used + 1 < cap) {
                out[used] = ch;
                used++;
            }
        }
    }
    out[used] = '\0';
}

int parse_lyrics(const char *text, Song *song) {
    const char *cursor = text;
    song->nwords = 0;
    song->nlines = 0;
    while (1) {
        const char *slash = strchr(cursor, '/');
        size_t seg_len = slash == NULL ? strlen(cursor) : (size_t)(slash - cursor);
        const char *end = cursor + seg_len;
        const char *scan = cursor;
        int line_start = song->nwords;
        while (scan < end) {
            const char *under = strchr(scan, '_');
            const char *token_end = under == NULL ? end : under;
            if (token_end > end) {
                token_end = end;
            }
            char token[WORD_LEN];
            size_t token_len = (size_t)(token_end - scan);
            if (token_len >= WORD_LEN) {
                return -2;
            }
            if (token_len > 0) {
                char norm[WORD_LEN];
                memcpy(norm, scan, token_len);
                norm[token_len] = '\0';
                normalize_word(norm, token, WORD_LEN);
                if (token[0] != '\0') {
                    if (song->nwords >= MAX_WORDS) {
                        return -2;
                    }
                    strcpy(song->words[song->nwords], token);
                    song->nwords++;
                }
            }
            if (under == NULL || under >= end) {
                break;
            }
            scan = under + 1;
        }
        if (song->nwords > line_start) {
            song->line_end[song->nlines] = song->nwords;
            song->nlines++;
        }
        if (slash == NULL) {
            break;
        }
        cursor = slash + 1;
    }
    return song->nwords;
}
