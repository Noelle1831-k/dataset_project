#include "common.h"

static bool lex_isspace(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

char *lex_trim(char *line) {
    size_t len = strlen(line);
    size_t start = 0;
    while (len > 0 && lex_isspace(line[len - 1])) {
        line[len - 1] = '\0';
        len -= 1;
    }
    while (line[start] != '\0' && lex_isspace(line[start])) {
        start += 1;
    }
    return line + start;
}

static bool lex_charset_ok(const char *text, int max_len, const char *alphabet) {
    int index = 0;
    if (text == NULL || max_len <= 0) {
        return false;
    }
    while (text[index] != '\0') {
        if (index >= max_len) {
            return false;
        }
        if (strchr(alphabet, text[index]) == NULL) {
            return false;
        }
        index += 1;
    }
    return index > 0;
}

bool lex_valid_cell(const char *text, int max_len) {
    return lex_charset_ok(text, max_len,
                          "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-.:@");
}

bool lex_valid_ident(const char *text, int max_len) {
    return lex_charset_ok(text, max_len,
                          "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-");
}

bool lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    int64_t value = 0;
    int sign = 1;
    size_t index = 0;
    size_t digits;
    *out = 0;
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    digits = strlen(text) - index;
    if (digits == 0 || digits > 13) {
        return false;
    }
    while (text[index] != '\0') {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        value = value * 10 + (int64_t)(text[index] - '0');
        if (value > 1000000000000LL) {
            return false;
        }
        index += 1;
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

static void lex_copy(char *dst, size_t cap, const char *src) {
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

static bool lex_kv_insert(Token *tok, const char *key, const char *value) {
    int at = 0;
    while (at < tok->kv_count && strcmp(tok->kv[at].key, key) < 0) {
        at += 1;
    }
    if (at < tok->kv_count && strcmp(tok->kv[at].key, key) == 0) {
        return false;
    }
    if (tok->kv_count >= KV_MAX) {
        return false;
    }
    if (at < tok->kv_count) {
        memmove(&tok->kv[at + 1], &tok->kv[at],
                sizeof(KvPair) * (size_t)(tok->kv_count - at));
    }
    lex_copy(tok->kv[at].key, KEY_LEN, key);
    lex_copy(tok->kv[at].value, VAL_LEN, value);
    tok->kv_count += 1;
    return true;
}

void lex_tokenize(const char *line, Token *tok) {
    char words[16][WORD_LEN];
    int word_count = 0;
    int index = 0;
    memset(tok, 0, sizeof(Token));
    while (line[index] != '\0') {
        int length = 0;
        while (line[index] != '\0' && lex_isspace(line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        while (line[index] != '\0' && !lex_isspace(line[index])) {
            if (length < WORD_LEN - 1 && word_count < 16) {
                words[word_count][length] = line[index];
                length += 1;
            }
            index += 1;
        }
        if (word_count < 16) {
            words[word_count][length] = '\0';
            word_count += 1;
        }
    }
    if (word_count == 0) {
        return;
    }
    lex_copy(tok->cmd, CMD_LEN, words[0]);
    for (index = 0; tok->cmd[index] != '\0'; index += 1) {
        tok->cmd[index] = (char)toupper((unsigned char)tok->cmd[index]);
    }
    for (index = 1; index < word_count; index += 1) {
        char *eq = strchr(words[index], '=');
        if (eq == NULL || eq == words[index] || eq[1] == '\0') {
            if (tok->pos_count < POS_MAX) {
                lex_copy(tok->pos[tok->pos_count], WORD_LEN, words[index]);
                tok->pos_count += 1;
            }
            continue;
        }
        {
            char key[KEY_LEN];
            size_t klen = (size_t)(eq - words[index]);
            if (klen == 0) {
                if (tok->pos_count < POS_MAX) {
                    lex_copy(tok->pos[tok->pos_count], WORD_LEN, words[index]);
                    tok->pos_count += 1;
                }
                continue;
            }
            if (klen >= KEY_LEN) {
                klen = KEY_LEN - 1;
            }
            memcpy(key, words[index], klen);
            key[klen] = '\0';
            for (size_t pos = 0; pos < klen; pos += 1) {
                key[pos] = (char)tolower((unsigned char)key[pos]);
            }
            if (!lex_kv_insert(tok, key, eq + 1)) {
                tok->duplicate = 1;
                return;
            }
        }
    }
}

const char *tok_kv(const Token *tok, const char *key) {
    int index;
    for (index = 0; index < tok->kv_count; index += 1) {
        if (strcmp(tok->kv[index].key, key) == 0) {
            return tok->kv[index].value;
        }
    }
    return NULL;
}

bool tok_has(const Token *tok, const char *key) {
    return tok_kv(tok, key) != NULL;
}
