#include "app.h"
#include <ctype.h>

const char *GENRES[GENRE_COUNT] = {
    "classical", "electro", "folk", "hiphop", "jazz", "metal", "pop", "rock"
};

int tokenize_line(char *line, char tokens[MAX_TOKENS][MAX_TOKEN_LEN], int cap) {
    int count = 0;
    int pos = 0;
    int index = 0;
    while (line[pos] != '\0') {
        char ch = line[pos];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v') {
            if (index > 0) {
                tokens[count][index] = '\0';
                count += 1;
                index = 0;
                if (count >= cap) {
                    return count;
                }
            }
        } else if (index < MAX_TOKEN_LEN - 1) {
            tokens[count][index] = ch;
            index += 1;
        }
        pos += 1;
    }
    if (index > 0 && count < cap) {
        tokens[count][index] = '\0';
        count += 1;
    }
    return count;
}

bool parse_int(const char *text, ll *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int index = 0;
    ll sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    ll current = 0;
    while (text[index] != '\0') {
        char digit = text[index];
        if (digit < '0' || digit > '9') {
            return false;
        }
        current = current * 10 + (ll)(digit - '0');
        if (current > INT32_MAX_VALUE) {
            return false;
        }
        index += 1;
    }
    *value = sign * current;
    return true;
}

bool valid_id(const char *text) {
    if (text == NULL) {
        return false;
    }
    int length = (int)strlen(text);
    if (length < 1 || length > 31) {
        return false;
    }
    for (int i = 0; i < length; ++i) {
        char ch = text[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(alpha || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool valid_genre(const char *text) {
    if (text == NULL) {
        return false;
    }
    for (int i = 0; i < GENRE_COUNT; ++i) {
        if (strcmp(text, GENRES[i]) == 0) {
            return true;
        }
    }
    return false;
}

void upper_text(const char *src, char *dst, int cap) {
    int index = 0;
    while (src[index] != '\0' && index < cap - 1) {
        dst[index] = (char)toupper((unsigned char)src[index]);
        index += 1;
    }
    dst[index] = '\0';
}
