#include "app.h"

#include <ctype.h>

int tokenize_line(const char *line, Token *tokens, int capacity) {
    int count = 0;
    int length = 0;
    bool inside = false;
    size_t pos = 0;
    while (line[pos] != '\0') {
        unsigned char ch = (unsigned char)line[pos];
        if (isspace(ch)) {
            if (inside) {
                tokens[count][length] = '\0';
                count += 1;
                length = 0;
                inside = false;
                if (count >= capacity) {
                    return count;
                }
            }
        } else {
            if (!inside) {
                inside = true;
                length = 0;
            }
            if (length < TOKEN_SIZE - 1) {
                tokens[count][length] = line[pos];
                length += 1;
            }
        }
        pos += 1;
    }
    if (inside && count < capacity) {
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

bool parse_integer(const char *text, long long *value) {
    size_t length = strlen(text);
    if (length == 0) {
        return false;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == length) {
        return false;
    }
    long long total = 0;
    for (size_t i = start; i < length; i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > 1000000000LL) {
            return false;
        }
    }
    *value = start == 1 ? -total : total;
    return true;
}

bool parse_id(const char *text, int *value) {
    long long parsed = 0;
    if (!parse_integer(text, &parsed) || parsed <= 0) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool valid_name(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 32) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        unsigned char ch = (unsigned char)text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool is_kind(const char *text) {
    return strcmp(text, "plant") == 0 || strcmp(text, "animal") == 0 ||
           strcmp(text, "fungus") == 0 || strcmp(text, "bird") == 0;
}

bool is_habitat(const char *text) {
    return strcmp(text, "forest") == 0 || strcmp(text, "meadow") == 0 ||
           strcmp(text, "wetland") == 0 || strcmp(text, "mountain") == 0 ||
           strcmp(text, "coast") == 0;
}

bool is_field(const char *text) {
    return strcmp(text, "kind") == 0 || strcmp(text, "habitat") == 0 ||
           strcmp(text, "rarity") == 0 || strcmp(text, "count") == 0 ||
           strcmp(text, "name") == 0;
}

void copy_text(char *destination, size_t capacity, const char *source) {
    size_t index = 0;
    while (index + 1 < capacity && source[index] != '\0') {
        destination[index] = source[index];
        index += 1;
    }
    destination[index] = '\0';
}
