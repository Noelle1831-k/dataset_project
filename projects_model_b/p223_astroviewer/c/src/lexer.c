#include "common.h"

static const char ID_CHARS[] =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";
static const char WORD_CHARS[] =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-";

void fault_clear(Fault *fault) {
    fault->code = NULL;
}

bool fault_raised(const Fault *fault) {
    return fault->code != NULL;
}

void fault_raise(Fault *fault, const char *code) {
    if (fault->code == NULL) {
        fault->code = code;
    }
}

bool lex_charset_ok(const char *text, const char *allowed, size_t lo, size_t hi) {
    size_t len = strlen(text);
    if (len < lo || len > hi) {
        return false;
    }
    for (size_t i = 0; i < len; ++i) {
        if (strchr(allowed, text[i]) == NULL) {
            return false;
        }
    }
    return true;
}

void text_upper(char *text) {
    for (char *p = text; *p != '\0'; ++p) {
        *p = (char)toupper((unsigned char)*p);
    }
}

void i64_text(int64_t value, char *buf, size_t cap) {
    snprintf(buf, cap, "%" PRId64, value);
}

bool text_equals(const char *left, const char *right) {
    return strcmp(left, right) == 0;
}

StatusCode lex_tokenize(char *line, TokenList *out, Fault *fault) {
    out->count = 0;
    char *start = line;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start += 1;
    }
    if (*start == '\0') {
        return ST_OK;
    }
    char *end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) {
        end -= 1;
    }
    *end = '\0';
    if (strlen(start) > 512) {
        fault_raise(fault, "SYNTAX");
        return ST_BAD_ARG;
    }
    char *cursor = start;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            *cursor = '\0';
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (out->count >= ASTRA_MAX_TOKENS) {
            fault_raise(fault, "SYNTAX");
            return ST_BAD_ARG;
        }
        out->items[out->count] = cursor;
        out->count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
    }
    return ST_OK;
}

StatusCode lex_decode_int(const char *raw, int64_t lo, int64_t hi, int64_t *out, Fault *fault) {
    const char *body = raw;
    bool negative = false;
    if (*body == '-') {
        negative = true;
        body += 1;
    }
    size_t len = strlen(body);
    if (len == 0 || len > 6) {
        fault_raise(fault, "SYNTAX");
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < len; ++i) {
        if (body[i] < '0' || body[i] > '9') {
            fault_raise(fault, "SYNTAX");
            return ST_BAD_ARG;
        }
    }
    int64_t magnitude = (int64_t)strtoll(body, NULL, 10);
    int64_t value = negative ? -magnitude : magnitude;
    if (value < lo || value > hi) {
        fault_raise(fault, "RANGE");
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_decode_id(const char *raw, char *out, Fault *fault) {
    if (!lex_charset_ok(raw, ID_CHARS, 1, ASTRA_MAX_ID)) {
        fault_raise(fault, "SYNTAX");
        return ST_BAD_ARG;
    }
    memcpy(out, raw, strlen(raw) + 1);
    return ST_OK;
}

StatusCode lex_decode_word(const char *raw, char *out, Fault *fault) {
    if (!lex_charset_ok(raw, WORD_CHARS, 1, ASTRA_MAX_ID)) {
        fault_raise(fault, "SYNTAX");
        return ST_BAD_ARG;
    }
    memcpy(out, raw, strlen(raw) + 1);
    return ST_OK;
}

StatusCode lex_decode_kind(const char *raw, KindId *out, Fault *fault) {
    KindId kind = KIND_STAR;
    if (dom_parse_kind(raw, &kind) != ST_OK) {
        fault_raise(fault, "ARG");
        return ST_BAD_ARG;
    }
    *out = kind;
    return ST_OK;
}

StatusCode lex_parse_pairs(TokenList *tokens, const char *const *allowed, int allowed_count,
                           PairSet *out, Fault *fault) {
    out->count = 0;
    for (int i = 0; i < tokens->count; ++i) {
        char *tok = tokens->items[i];
        char *eq = strchr(tok, '=');
        if (eq == NULL || eq == tok || eq[1] == '\0') {
            fault_raise(fault, "SYNTAX");
            return ST_BAD_ARG;
        }
        *eq = '\0';
        const char *key = tok;
        const char *value = eq + 1;
        bool known = false;
        for (int k = 0; k < allowed_count; ++k) {
            if (strcmp(allowed[k], key) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            fault_raise(fault, "SYNTAX");
            return ST_BAD_ARG;
        }
        for (int k = 0; k < out->count; ++k) {
            if (strcmp(out->items[k].key, key) == 0) {
                fault_raise(fault, "SYNTAX");
                return ST_BAD_ARG;
            }
        }
        if (out->count >= ASTRA_MAX_PAIRS) {
            fault_raise(fault, "SYNTAX");
            return ST_BAD_ARG;
        }
        out->items[out->count].key = key;
        out->items[out->count].value = value;
        out->count += 1;
    }
    return ST_OK;
}

const char *pair_get(const PairSet *pairs, const char *key) {
    for (int i = 0; i < pairs->count; ++i) {
        if (strcmp(pairs->items[i].key, key) == 0) {
            return pairs->items[i].value;
        }
    }
    return NULL;
}

StatusCode lex_require_keys(const PairSet *pairs, const char *const *keys, int key_count,
                            Fault *fault) {
    for (int i = 0; i < key_count; ++i) {
        if (pair_get(pairs, keys[i]) == NULL) {
            fault_raise(fault, "ARG");
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
