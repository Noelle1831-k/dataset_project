#include "common.h"

static bool token_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

static bool valid_token(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 31) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        if (!token_char(text[index])) {
            return false;
        }
    }
    return true;
}

static int key_bit(const char *key) {
    static const char *keys[] = {
        "id", "name", "folder", "tag", "cond", "minqty", "maxqty",
        "minvalue", "maxvalue", "sort", "order", "limit"
    };
    for (int index = 0; index < 12; index++) {
        if (strcmp(key, keys[index]) == 0) {
            return index;
        }
    }
    return -1;
}

void lex_upper(char *text) {
    for (size_t index = 0; text[index] != '\0'; index++) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

const char *lex_code(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOTFOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_RANGE: return "RANGE";
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN: return "UNKNOWN";
        case ST_DUP: return "DUP";
        case ST_STATE: return "STATE";
        default: return "STATE";
    }
}

StatusCode lex_split(const char *line, TokenList *tokens) {
    tokens->count = 0;
    size_t position = 0;
    while (line[position] != '\0') {
        while (isspace((unsigned char)line[position])) {
            position++;
        }
        if (line[position] == '\0') {
            break;
        }
        if (tokens->count >= MAX_TOKENS) {
            return ST_SYNTAX;
        }
        size_t length = 0;
        while (line[position] != '\0' && !isspace((unsigned char)line[position])) {
            if (length + 1 >= TOKEN_TEXT) {
                return ST_BAD_ARG;
            }
            tokens->items[tokens->count][length++] = line[position++];
        }
        tokens->items[tokens->count][length] = '\0';
        tokens->count++;
    }
    return ST_OK;
}

StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (text[start] == '\0') {
        return ST_BAD_ARG;
    }
    uint64_t value = 0;
    uint64_t limit = text[0] == '-' ? UINT64_C(9223372036854775808)
                                    : UINT64_C(9223372036854775807);
    for (size_t index = start; text[index] != '\0'; index++) {
        if (text[index] < '0' || text[index] > '9') {
            return ST_BAD_ARG;
        }
        uint64_t digit = (uint64_t)(text[index] - '0');
        if (value > (limit - digit) / 10) {
            return ST_RANGE;
        }
        value = value * 10 + digit;
    }
    int64_t signed_value;
    if (text[0] == '-') {
        signed_value = value == UINT64_C(9223372036854775808)
            ? INT64_MIN : -(int64_t)value;
    } else {
        signed_value = (int64_t)value;
    }
    if (signed_value < low || signed_value > high) {
        return ST_RANGE;
    }
    *out = signed_value;
    return ST_OK;
}

StatusCode lex_query(const TokenList *tokens, size_t start, SearchQuery *query) {
    memset(query, 0, sizeof(*query));
    query->min_qty = 1;
    query->max_qty = 999;
    query->min_value = 0;
    query->max_value = 9999;
    query->limit = 100;
    strcpy(query->sort, "id");
    strcpy(query->order, "asc");
    uint32_t seen = 0;
    for (size_t index = start; index < tokens->count; index++) {
        const char *token = tokens->items[index];
        const char *equals = strchr(token, '=');
        if (equals == NULL) {
            return ST_SYNTAX;
        }
        char key[16];
        size_t key_len = (size_t)(equals - token);
        if (key_len == 0 || key_len >= sizeof(key) || equals[1] == '\0') {
            return ST_UNKNOWN;
        }
        memcpy(key, token, key_len);
        key[key_len] = '\0';
        const char *value = equals + 1;
        int bit = key_bit(key);
        if (bit < 0) {
            return ST_UNKNOWN;
        }
        uint32_t mask = UINT32_C(1) << bit;
        if (seen & mask) {
            return ST_BAD_ARG;
        }
        seen |= mask;
        if (strcmp(key, "sort") == 0) {
            if (strcmp(value, "id") != 0 && strcmp(value, "name") != 0 &&
                strcmp(value, "value") != 0 && strcmp(value, "qty") != 0 &&
                strcmp(value, "cond") != 0 && strcmp(value, "score") != 0) {
                return ST_BAD_ARG;
            }
            strncpy(query->sort, value, sizeof(query->sort) - 1);
        } else if (strcmp(key, "order") == 0) {
            if (strcmp(value, "asc") != 0 && strcmp(value, "desc") != 0) {
                return ST_BAD_ARG;
            }
            strncpy(query->order, value, sizeof(query->order) - 1);
        } else if (strcmp(key, "limit") == 0) {
            StatusCode status = lex_decode_int(value, 1, 100, &query->limit);
            if (status != ST_OK) {
                return status;
            }
        } else if (strcmp(key, "minqty") == 0 || strcmp(key, "maxqty") == 0) {
            int64_t parsed = 0;
            StatusCode status = lex_decode_int(value, 1, 999, &parsed);
            if (status != ST_OK) {
                return status;
            }
            if (key[0] == 'm' && key[1] == 'i') query->min_qty = parsed;
            else query->max_qty = parsed;
        } else if (strcmp(key, "minvalue") == 0 || strcmp(key, "maxvalue") == 0) {
            int64_t parsed = 0;
            StatusCode status = lex_decode_int(value, 0, 10000, &parsed);
            if (status != ST_OK) {
                return status;
            }
            if (key[0] == 'm' && key[1] == 'i') query->min_value = parsed;
            else query->max_value = parsed;
        } else {
            if (!valid_token(value)) {
                return ST_BAD_ARG;
            }
            if (strcmp(key, "id") == 0) {
                query->has_id = true;
                strcpy(query->id, value);
            } else if (strcmp(key, "name") == 0) {
                query->has_name = true;
                strcpy(query->name, value);
            } else if (strcmp(key, "folder") == 0) {
                query->has_folder = true;
                strcpy(query->folder, value);
            } else if (strcmp(key, "tag") == 0) {
                query->has_tag = true;
                strcpy(query->tag, value);
            } else if (strlen(value) >= sizeof(query->cond)) {
                return ST_BAD_ARG;
            } else {
                query->has_cond = true;
                strcpy(query->cond, value);
                lex_upper(query->cond);
            }
        }
    }
    if (query->min_qty > query->max_qty || query->min_value > query->max_value) {
        return ST_RANGE;
    }
    return ST_OK;
}
