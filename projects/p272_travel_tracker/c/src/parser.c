#include "app.h"

static const char *ERRORS[] = {
    "",
    "ERR SYNTAX",
    "ERR ARG",
    "ERR DUP",
    "ERR NOTFOUND",
    "ERR EMPTY",
    "ERR DOMAIN",
    "ERR RANGE"
};

const char *err_text(ErrCode code) {
    if (code < ERR_NONE || code > ERR_RANGE) {
        return "ERR SYNTAX";
    }
    return ERRORS[code];
}

void print_error(ErrCode code) {
    printf("%s\n", err_text(code));
}

int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

int tokenize_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    int pos = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && is_space_char(line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        int used = 0;
        while (line[pos] != '\0' && !is_space_char(line[pos])) {
            if (used < TOKEN_LEN - 1) {
                tokens[count][used] = line[pos];
                used += 1;
            }
            pos += 1;
        }
        tokens[count][used] = '\0';
        count += 1;
        if (count >= max_tokens) {
            break;
        }
    }
    return count;
}

int parse_int(const char *token, long long *out) {
    size_t index = 0;
    bool negative = false;
    if (token[0] == '\0') {
        return 0;
    }
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
        if (token[1] == '\0') {
            return 0;
        }
    }
    long long total = 0;
    for (; token[index] != '\0'; index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        total = total * 10 + (ch - '0');
        if (total > 1000000000000000LL) {
            return 0;
        }
    }
    *out = negative ? -total : total;
    return 1;
}

int valid_name(const char *token, int limit) {
    int length = 0;
    if (token == NULL) {
        return 0;
    }
    while (token[length] != '\0') {
        char ch = token[length];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return 0;
        }
        length += 1;
    }
    return length >= 1 && length <= limit;
}

static void bounds_of(const char *field, long long *low, long long *high) {
    *low = 0;
    *high = 0;
    if (strcmp(field, "year") == 0) {
        *low = 1900;
        *high = 2100;
    } else if (strcmp(field, "days") == 0) {
        *low = 1;
        *high = 365;
    } else if (strcmp(field, "rating") == 0) {
        *low = 0;
        *high = 100;
    } else if (strcmp(field, "cost") == 0) {
        *low = 0;
        *high = 10000000;
    }
}

int in_bounds(const char *field, long long value) {
    long long low = 0;
    long long high = 0;
    bounds_of(field, &low, &high);
    return value >= low && value <= high;
}

ErrCode validate_add(char tokens[][TOKEN_LEN], int count, Trip *trip) {
    long long year = 0;
    long long days = 0;
    long long rating = 0;
    long long cost = 0;
    if (count != 6) {
        return ERR_SYNTAX;
    }
    if (!valid_name(tokens[0], 16) || !valid_name(tokens[1], 24)) {
        return ERR_DOMAIN;
    }
    if (!parse_int(tokens[2], &year) || !parse_int(tokens[3], &days) ||
        !parse_int(tokens[4], &rating) || !parse_int(tokens[5], &cost)) {
        return ERR_SYNTAX;
    }
    if (!in_bounds("year", year) || !in_bounds("days", days) ||
        !in_bounds("rating", rating) || !in_bounds("cost", cost)) {
        return ERR_DOMAIN;
    }
    memset(trip, 0, sizeof(Trip));
    strncpy(trip->id, tokens[0], NAME_LEN - 1);
    strncpy(trip->dest, tokens[1], DEST_LEN - 1);
    trip->year = year;
    trip->days = days;
    trip->rating = rating;
    trip->cost = cost;
    return ERR_NONE;
}

ErrCode validate_field(const char *field, const char *token,
                       char *text_out, long long *num_out) {
    if (strcmp(field, "dest") == 0) {
        if (!valid_name(token, 24)) {
            return ERR_DOMAIN;
        }
        strncpy(text_out, token, DEST_LEN - 1);
        text_out[DEST_LEN - 1] = '\0';
        *num_out = 0;
        return ERR_NONE;
    }
    if (strcmp(field, "year") != 0 && strcmp(field, "days") != 0 &&
        strcmp(field, "rating") != 0 && strcmp(field, "cost") != 0) {
        return ERR_ARG;
    }
    if (!parse_int(token, num_out)) {
        return ERR_SYNTAX;
    }
    if (!in_bounds(field, *num_out)) {
        return ERR_DOMAIN;
    }
    text_out[0] = '\0';
    return ERR_NONE;
}
