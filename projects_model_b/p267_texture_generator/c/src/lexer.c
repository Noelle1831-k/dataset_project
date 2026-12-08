#include "common.h"

typedef struct {
    const char *name;
    int64_t lo;
    int64_t hi;
} BoundEntry;

typedef struct {
    const char *cmd;
    const char *keys[7];
    int count;
} CommandKeys;

static const BoundEntry kBounds[] = {
    {"seed", 0, 65535}, {"scale", 1, 64}, {"octaves", 1, 8}, {"contrast", 0, 100},
    {"min_contrast", 0, 100}, {"max_contrast", 0, 100}, {"limit", 1, 500},
    {"top", 1, 50}, {"steps", 1, 50},
};

static const CommandKeys kCommands[] = {
    {"DEFINE", {"id", "seed", "scale", "octaves", "contrast", "blend", "tiling"}, 7},
    {"UPDATE", {"id", "seed", "scale", "octaves", "contrast", "blend", "tiling"}, 7},
    {"REMOVE", {"id", NULL, NULL, NULL, NULL, NULL, NULL}, 1},
    {"FILTER", {"blend", "tiling", "min_contrast", "max_contrast", "sort", "order", "limit"}, 7},
    {"LEADERBOARD", {"key", "top", NULL, NULL, NULL, NULL, NULL}, 2},
    {"REPORT", {"id", "mode", NULL, NULL, NULL, NULL, NULL}, 2},
    {"ROLLBACK", {"steps", NULL, NULL, NULL, NULL, NULL, NULL}, 1},
};

static const char *const kBlendNames[] = {"NORMAL", "ADD", "MULTIPLY", "OVERLAY"};
static const char *const kTilingNames[] = {"CLAMP", "SEAMLESS"};

int lex_tokenize(const char *line, char (*tokens)[LEX_TOKEN_MAX], int cap) {
    int count = 0;
    const char *p = line;
    while (*p != '\0' && count < cap) {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        size_t len = 0;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            if (len + 1 < (size_t)LEX_TOKEN_MAX) {
                tokens[count][len] = *p;
                len += 1;
            }
            p += 1;
        }
        tokens[count][len] = '\0';
        count += 1;
    }
    return count;
}

bool lex_is_ident(const char *tok) {
    if (tok == NULL) {
        return false;
    }
    size_t len = strlen(tok);
    if (len < 1 || len > TEX_ID_MAX) {
        return false;
    }
    if (!(tok[0] >= 'a' && tok[0] <= 'z')) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = tok[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool lex_to_int(const char *text, int64_t *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t len = strlen(text);
    if (len > 13) {
        return false;
    }
    size_t start = (text[0] == '-') ? 1 : 0;
    if (start >= len || len - start > 12) {
        return false;
    }
    int64_t value = 0;
    for (size_t i = start; i < len; i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        value = value * 10 + (int64_t)(text[i] - '0');
    }
    *out = (start == 1) ? -value : value;
    return true;
}

StatusCode lex_parse_pairs(char (*tokens)[LEX_TOKEN_MAX], int ntokens,
                           FieldPair *pairs, int *npairs) {
    int n = 0;
    for (int i = 0; i < ntokens; i += 1) {
        char *tok = tokens[i];
        char *eq = strchr(tok, '=');
        if (eq == NULL || eq == tok || eq[1] == '\0') {
            return ST_SYNTAX;
        }
        if (strchr(eq + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        size_t klen = (size_t)(eq - tok);
        if (klen == 0 || klen >= sizeof(pairs[0].key)) {
            return ST_SYNTAX;
        }
        for (size_t k = 0; k < klen; k += 1) {
            char ch = tok[k];
            if (!(ch >= 'a' && ch <= 'z') && ch != '_') {
                return ST_SYNTAX;
            }
        }
        size_t vlen = strlen(eq + 1);
        if (vlen >= sizeof(pairs[0].value)) {
            return ST_SYNTAX;
        }
        if (n >= MAX_FIELDS) {
            return ST_SYNTAX;
        }
        memcpy(pairs[n].key, tok, klen);
        pairs[n].key[klen] = '\0';
        memcpy(pairs[n].value, eq + 1, vlen + 1);
        for (int j = 0; j < n; j += 1) {
            if (strcmp(pairs[j].key, pairs[n].key) == 0) {
                return ST_BAD_ARG;
            }
        }
        n += 1;
    }
    *npairs = n;
    return ST_OK;
}

StatusCode lex_check_keys(const char *cmd, const FieldPair *pairs, int npairs) {
    const CommandKeys *entry = NULL;
    for (size_t i = 0; i < sizeof kCommands / sizeof kCommands[0]; i += 1) {
        if (strcmp(cmd, kCommands[i].cmd) == 0) {
            entry = &kCommands[i];
            break;
        }
    }
    if (entry == NULL) {
        return ST_SYNTAX;
    }
    for (int p = 0; p < npairs; p += 1) {
        bool known = false;
        for (int k = 0; k < entry->count; k += 1) {
            if (strcmp(pairs[p].key, entry->keys[k]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

bool lex_in_bounds(const char *name, int64_t value) {
    for (size_t i = 0; i < sizeof kBounds / sizeof kBounds[0]; i += 1) {
        if (strcmp(name, kBounds[i].name) == 0) {
            return value >= kBounds[i].lo && value <= kBounds[i].hi;
        }
    }
    return false;
}

StatusCode lex_decode_int(const char *name, const char *raw, int64_t *out) {
    int64_t value = 0;
    if (!lex_to_int(raw, &value)) {
        return ST_BAD_ARG;
    }
    if (!lex_in_bounds(name, value)) {
        return ST_BOUNDS;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_decode_mode(const char *raw, const char *const *table, int count, int *index) {
    char upper[LEX_TOKEN_MAX];
    size_t len = strlen(raw);
    if (len >= sizeof upper) {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < len; i += 1) {
        upper[i] = (char)toupper((unsigned char)raw[i]);
    }
    upper[len] = '\0';
    for (int i = 0; i < count; i += 1) {
        if (strcmp(upper, table[i]) == 0) {
            *index = i;
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_decode_blend(const char *raw, BlendMode *out) {
    int index = 0;
    StatusCode st = lex_decode_mode(raw, kBlendNames, (int)BLEND_COUNT, &index);
    if (st != ST_OK) {
        return st;
    }
    *out = (BlendMode)index;
    return ST_OK;
}

StatusCode lex_decode_tiling(const char *raw, TilingMode *out) {
    int index = 0;
    StatusCode st = lex_decode_mode(raw, kTilingNames, (int)TILE_COUNT, &index);
    if (st != ST_OK) {
        return st;
    }
    *out = (TilingMode)index;
    return ST_OK;
}

const char *lex_field(const FieldPair *pairs, int npairs, const char *key) {
    for (int i = 0; i < npairs; i += 1) {
        if (strcmp(pairs[i].key, key) == 0) {
            return pairs[i].value;
        }
    }
    return NULL;
}
