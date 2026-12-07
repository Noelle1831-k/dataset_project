#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

void output_clear(Output *out) {
    out->count = 0;
}

void output_add(Output *out, const char *line) {
    if (out->count >= OUT_COUNT) {
        return;
    }
    snprintf(out->lines[out->count], OUT_LEN, "%s", line);
    out->count += 1;
}

const char *error_name(ErrorCode code) {
    switch (code) {
        case ERR_NONE: return "NONE";
        case ERR_BAD_ARGS: return "BAD_ARGS";
        case ERR_BAD_ID: return "BAD_ID";
        case ERR_DUP_ID: return "DUP_ID";
        case ERR_UNKNOWN_ID: return "UNKNOWN_ID";
        case ERR_RANGE: return "RANGE";
        case ERR_BAD_MODE: return "BAD_MODE";
        case ERR_DUP_MISSION: return "DUP_MISSION";
        case ERR_DUP_PLAYER: return "DUP_PLAYER";
        case ERR_UNKNOWN_MISSION: return "UNKNOWN_MISSION";
        case ERR_DUP_CLAIM: return "DUP_CLAIM";
        case ERR_LATE_REQUIRED: return "LATE_REQUIRED";
        case ERR_BAD_FLAG: return "BAD_FLAG";
        case ERR_NO_UNDO: return "NO_UNDO";
        case ERR_UNKNOWN_COMMAND: return "UNKNOWN_COMMAND";
        case ERR_CAPACITY: return "CAPACITY";
        default: return "INTERNAL";
    }
}

ErrorCode tokenize_line(const char *line, TokenList *tokens) {
    int length = (int)strlen(line);
    int index = 0;
    tokens->count = 0;
    while (index < length) {
        while (index < length && is_space_char(line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        if (tokens->count >= TOKEN_COUNT) {
            return ERR_BAD_ARGS;
        }
        int used = 0;
        while (index < length && !is_space_char(line[index])) {
            if (used < TOKEN_LEN - 1) {
                tokens->items[tokens->count][used] = line[index];
                used += 1;
            }
            index += 1;
        }
        tokens->items[tokens->count][used] = '\0';
        tokens->count += 1;
    }
    return ERR_NONE;
}

ErrorCode parse_int(const char *text, int low, int high, int *value) {
    int index = 0;
    int sign = 1;
    if (text[0] == '\0') {
        return ERR_BAD_ARGS;
    }
    if (text[0] == '+') {
        index = 1;
    } else if (text[0] == '-') {
        index = 1;
        sign = -1;
    }
    if (text[index] == '\0') {
        return ERR_BAD_ARGS;
    }
    long long number = 0;
    while (text[index] != '\0') {
        if (text[index] < '0' || text[index] > '9') {
            return ERR_BAD_ARGS;
        }
        number = number * 10 + (text[index] - '0');
        if (number > 1000000000LL) {
            return ERR_RANGE;
        }
        index += 1;
    }
    number *= sign;
    if (number < low || number > high) {
        return ERR_RANGE;
    }
    *value = (int)number;
    return ERR_NONE;
}

ErrorCode parse_id(const char *text, char out[ID_MAX]) {
    int length = (int)strlen(text);
    if (length < 1 || length > 16) {
        return ERR_BAD_ID;
    }
    for (int i = 0; i < length; i += 1) {
        char ch = text[i];
        int letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return ERR_BAD_ID;
        }
    }
    snprintf(out, ID_MAX, "%s", text);
    return ERR_NONE;
}

ErrorCode parse_flag(const char *text, int *value) {
    if (strcmp(text, "0") == 0) {
        *value = 0;
        return ERR_NONE;
    }
    if (strcmp(text, "1") == 0) {
        *value = 1;
        return ERR_NONE;
    }
    return ERR_BAD_FLAG;
}

ErrorCode parse_claims(const char *text, const Challenge *challenge, ClaimList *claims) {
    claims->count = 0;
    if (strcmp(text, "-") == 0) {
        return ERR_NONE;
    }
    int start = 0;
    int length = (int)strlen(text);
    while (start <= length) {
        int comma = start;
        while (comma < length && text[comma] != ',') {
            comma += 1;
        }
        int part_length = comma - start;
        char part[ID_MAX];
        if (part_length >= ID_MAX) {
            return ERR_BAD_ID;
        }
        for (int i = 0; i < part_length; i += 1) {
            part[i] = text[start + i];
        }
        part[part_length] = '\0';
        char mid[ID_MAX];
        ErrorCode code = parse_id(part, mid);
        if (code != ERR_NONE) {
            return code;
        }
        for (int i = 0; i < claims->count; i += 1) {
            if (strcmp(claims->items[i], mid) == 0) {
                return ERR_DUP_CLAIM;
            }
        }
        if (find_mission_index(challenge, mid) < 0) {
            return ERR_UNKNOWN_MISSION;
        }
        if (claims->count >= MAX_CLAIMS) {
            return ERR_CAPACITY;
        }
        snprintf(claims->items[claims->count], ID_MAX, "%s", mid);
        claims->count += 1;
        if (comma >= length) {
            break;
        }
        start = comma + 1;
    }
    return ERR_NONE;
}

ErrorCode need_count(const TokenList *tokens, int count) {
    if (tokens->count != count) {
        return ERR_BAD_ARGS;
    }
    return ERR_NONE;
}
