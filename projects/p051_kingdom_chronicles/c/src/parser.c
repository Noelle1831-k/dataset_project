#include "app.h"

#include <stdarg.h>

static bool is_space(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return true;
    }
    if (ch == '\v' || ch == '\f') {
        return true;
    }
    return false;
}

int tokenize(const char *line, Tokens *tokens) {
    size_t length = strlen(line);
    size_t index = 0;
    int count = 0;
    tokens->count = 0;
    while (index < length) {
        while (index < length && is_space(line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        int chars = 0;
        while (index < length && !is_space(line[index])) {
            if (count < MAX_TOKENS && chars < MAX_TOKEN - 1) {
                tokens->items[count][chars] = line[index];
                chars += 1;
            }
            index += 1;
        }
        if (count < MAX_TOKENS) {
            tokens->items[count][chars] = '\0';
            count += 1;
        }
    }
    tokens->count = count;
    return count;
}

void keyword(const char *text, char *out, int out_size) {
    int limit = out_size - 1;
    int i = 0;
    while (text[i] != '\0' && i < limit) {
        char ch = text[i];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch + 32);
        }
        out[i] = ch;
        i += 1;
    }
    out[i] = '\0';
}

bool valid_id(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return false;
    }
    char first = text[0];
    bool letter = (first >= 'A' && first <= 'Z')
        || (first >= 'a' && first <= 'z');
    if (!letter) {
        return false;
    }
    for (size_t i = 1; i < length; i += 1) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parse_int(const char *text, long long *out) {
    const char *body = text;
    bool negate = false;
    if (*body == '\0') {
        return false;
    }
    if (*body == '+' || *body == '-') {
        negate = *body == '-';
        body += 1;
    }
    if (*body == '\0') {
        return false;
    }
    size_t length = strlen(body);
    if (length > 9) {
        return false;
    }
    long long value = 0;
    for (size_t i = 0; i < length; i += 1) {
        if (body[i] < '0' || body[i] > '9') {
            return false;
        }
        value = value * 10 + (body[i] - '0');
    }
    *out = negate ? -value : value;
    return true;
}

int int_in_range(const char *text, long long low, long long high,
                 long long *out) {
    long long value = 0;
    if (!parse_int(text, &value)) {
        return PARSE_BAD_ARG;
    }
    if (value < low || value > high) {
        return PARSE_RANGE;
    }
    *out = value;
    return PARSE_OK;
}

const char *status_code(int status) {
    if (status == PARSE_RANGE) {
        return "ARG_RANGE";
    }
    return "BAD_ARG";
}

long long bump(long long value, long long gain) {
    long long total = value + gain;
    if (total > RESOURCE_CAP) {
        return RESOURCE_CAP;
    }
    return total;
}

bool is_building(const char *name) {
    if (strcmp(name, "farm") == 0) {
        return true;
    }
    if (strcmp(name, "mine") == 0) {
        return true;
    }
    if (strcmp(name, "lumberyard") == 0) {
        return true;
    }
    if (strcmp(name, "barracks") == 0) {
        return true;
    }
    if (strcmp(name, "wall") == 0) {
        return true;
    }
    return false;
}

bool is_unit(const char *name) {
    if (strcmp(name, "infantry") == 0) {
        return true;
    }
    if (strcmp(name, "archer") == 0) {
        return true;
    }
    if (strcmp(name, "cavalry") == 0) {
        return true;
    }
    return false;
}

bool is_tech(const char *name) {
    if (strcmp(name, "agriculture") == 0) {
        return true;
    }
    if (strcmp(name, "metallurgy") == 0) {
        return true;
    }
    if (strcmp(name, "logistics") == 0) {
        return true;
    }
    return false;
}

bool building_cost(const char *name, long long *gold, long long *wood,
                   long long *stone) {
    if (strcmp(name, "farm") == 0) {
        *gold = 10;
        *wood = 5;
        *stone = 0;
        return true;
    }
    if (strcmp(name, "mine") == 0) {
        *gold = 15;
        *wood = 10;
        *stone = 0;
        return true;
    }
    if (strcmp(name, "lumberyard") == 0) {
        *gold = 12;
        *wood = 8;
        *stone = 0;
        return true;
    }
    if (strcmp(name, "barracks") == 0) {
        *gold = 20;
        *wood = 15;
        *stone = 5;
        return true;
    }
    if (strcmp(name, "wall") == 0) {
        *gold = 25;
        *wood = 5;
        *stone = 10;
        return true;
    }
    return false;
}

bool unit_cost(const char *name, long long *gold, long long *food,
               long long *wood) {
    if (strcmp(name, "infantry") == 0) {
        *gold = 5;
        *food = 3;
        *wood = 0;
        return true;
    }
    if (strcmp(name, "archer") == 0) {
        *gold = 8;
        *food = 4;
        *wood = 2;
        return true;
    }
    if (strcmp(name, "cavalry") == 0) {
        *gold = 12;
        *food = 6;
        *wood = 4;
        return true;
    }
    return false;
}

void lines_init(Lines *lines) {
    lines->rows = NULL;
    lines->count = 0;
    lines->cap = 0;
}

void lines_pushf(Lines *lines, const char *fmt, ...) {
    char buffer[MAX_LINE];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, ap);
    va_end(ap);
    if (lines->count >= lines->cap) {
        int next = lines->cap == 0 ? 8 : lines->cap * 2;
        char **rows = (char **)realloc(lines->rows,
                        (size_t)next * sizeof(char *));
        if (rows == NULL) {
            return;
        }
        lines->rows = rows;
        lines->cap = next;
    }
    size_t length = strlen(buffer);
    char *copy = (char *)malloc(length + 1);
    if (copy == NULL) {
        return;
    }
    memcpy(copy, buffer, length + 1);
    lines->rows[lines->count] = copy;
    lines->count += 1;
}

void lines_push_err(Lines *lines, const char *code) {
    lines_pushf(lines, "ERR %s", code);
}

void lines_free(Lines *lines) {
    for (int i = 0; i < lines->count; i += 1) {
        free(lines->rows[i]);
    }
    free(lines->rows);
    lines->rows = NULL;
    lines->count = 0;
    lines->cap = 0;
}
