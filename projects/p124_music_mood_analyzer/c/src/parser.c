#include "app.h"

void upper_copy(const char *text, char *out) {
    int index = 0;
    while (text[index] != '\0' && index < MAX_TOKEN_LEN - 1) {
        char ch = text[index];
        if (ch >= 'a' && ch <= 'z') {
            out[index] = (char)(ch - 32);
        } else {
            out[index] = ch;
        }
        index += 1;
    }
    out[index] = '\0';
}

void tokenize_line(const char *line, TokenList *out) {
    int pos = 0;
    int slot = 0;
    out->count = 0;
    while (line[pos] != '\0' && line[pos] != '\n' && line[pos] != '\r') {
        char ch = line[pos];
        if (ch == ' ' || ch == '\t') {
            pos += 1;
            continue;
        }
        int len = 0;
        while (line[pos] != '\0' && line[pos] != '\n' && line[pos] != '\r') {
            ch = line[pos];
            if (ch == ' ' || ch == '\t') {
                break;
            }
            if (slot < MAX_TOKENS && len < MAX_TOKEN_LEN - 1) {
                out->items[slot][len] = ch;
            }
            len += 1;
            pos += 1;
        }
        if (slot < MAX_TOKENS) {
            int stored = len;
            if (stored > MAX_TOKEN_LEN - 1) {
                stored = MAX_TOKEN_LEN - 1;
            }
            out->items[slot][stored] = '\0';
            slot += 1;
            out->count += 1;
        }
    }
}

int parse_int(const char *text, int *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int pos = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (text[0] == '+') {
        pos = 1;
    }
    if (text[pos] == '\0') {
        return 0;
    }
    long long total = 0;
    int digits = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        total = total * 10 + (long long)(ch - '0');
        digits += 1;
        if (digits > 12) {
            return 0;
        }
        pos += 1;
    }
    *out = (int)(sign * total);
    return 1;
}

int valid_id(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t len = strlen(text);
    if (len < 1 || len > MAX_ID_LEN) {
        return 0;
    }
    size_t index = 0;
    while (index < len) {
        int code = (int)text[index];
        if (code < 33 || code > 126) {
            return 0;
        }
        index += 1;
    }
    char upper[MAX_TOKEN_LEN];
    upper_copy(text, upper);
    if (strcmp(upper, "QUIT") == 0 || strcmp(upper, "EOF") == 0) {
        return 0;
    }
    return 1;
}

const char *validate_track_args(const TokenList *tokens, Track *out) {
    if (tokens->count != 6) {
        return "ARG_COUNT";
    }
    if (!valid_id(tokens->items[1])) {
        return "BAD_ID";
    }
    int values[4];
    for (int index = 2; index < 6; index += 1) {
        if (!parse_int(tokens->items[index], &values[index - 2])) {
            return "BAD_INT";
        }
    }
    if (values[0] < 30 || values[0] > 300) {
        return "RANGE";
    }
    for (int index = 1; index < 4; index += 1) {
        if (values[index] < 0 || values[index] > 100) {
            return "RANGE";
        }
    }
    memset(out, 0, sizeof(Track));
    strncpy(out->id, tokens->items[1], MAX_ID_LEN + 7);
    out->tempo = values[0];
    out->energy = values[1];
    out->valence = values[2];
    out->acoustic = values[3];
    out->score = (out->energy * 6 + out->valence * 2 + tempo_scaled(out->tempo)
                  + (100 - out->acoustic) * 2) / 5;
    const char *mood = classify_mood(out->score, out->energy, out->valence);
    strncpy(out->mood, mood, 15);
    return NULL;
}
