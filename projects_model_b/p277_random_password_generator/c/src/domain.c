#include "common.h"

static const char *UPPER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
static const char *LOWER = "abcdefghijklmnopqrstuvwxyz";
static const char *DIGITS = "0123456789";
static const char *SYMBOLS = "!@#$%^&*()-_=+[]{};:,.?/";
static const char *AMBIGUOUS = "O0oIl1|2Z5S8B";

int dom_class_count(const Recipe *recipe) {
    return recipe->upper + recipe->lower + recipe->digits + recipe->symbols;
}

void dom_clean_alphabet(const char *text, int ambiguous, char *out, size_t cap) {
    size_t used = 0;
    for (const char *p = text; *p != '\0'; ++p) {
        if (ambiguous && strchr(AMBIGUOUS, *p) != NULL) {
            continue;
        }
        if (used + 1 < cap) {
            out[used++] = *p;
        }
    }
    out[used] = '\0';
}

int dom_fill_pools(const Recipe *recipe, char storage[][POOL_BUF],
                   const char *pools[MAX_POOLS]) {
    int count = 0;
    if (recipe->upper) {
        dom_clean_alphabet(UPPER, recipe->ambiguous, storage[count], POOL_BUF);
        pools[count] = storage[count];
        count += 1;
    }
    if (recipe->lower) {
        dom_clean_alphabet(LOWER, recipe->ambiguous, storage[count], POOL_BUF);
        pools[count] = storage[count];
        count += 1;
    }
    if (recipe->digits) {
        dom_clean_alphabet(DIGITS, recipe->ambiguous, storage[count], POOL_BUF);
        pools[count] = storage[count];
        count += 1;
    }
    if (recipe->symbols) {
        dom_clean_alphabet(SYMBOLS, recipe->ambiguous, storage[count], POOL_BUF);
        pools[count] = storage[count];
        count += 1;
    }
    return count;
}

int dom_pool_size(const Recipe *recipe) {
    char storage[MAX_POOLS][POOL_BUF];
    const char *pools[MAX_POOLS];
    int count = dom_fill_pools(recipe, storage, pools);
    int total = 0;
    for (int i = 0; i < count; ++i) {
        total += (int)strlen(pools[i]);
    }
    return total;
}

int dom_ilog2(int value) {
    int bits = 0;
    while (value > 1) {
        value /= 2;
        bits += 1;
    }
    return bits;
}

int dom_signed_score(const Recipe *recipe) {
    if (!recipe->generated) {
        return 0;
    }
    int entropy = recipe->length * (dom_ilog2(dom_pool_size(recipe)) > 0
                                        ? dom_ilog2(dom_pool_size(recipe))
                                        : 1);
    return entropy + 100 * dom_class_count(recipe) +
           (recipe->symbols ? 25 : 0) + (recipe->digits ? 10 : 0);
}

void dom_invalidate(Recipe *recipe) {
    recipe->generated = false;
    recipe->password[0] = '\0';
    recipe->score = 0;
    recipe->entropy = 0;
    recipe->version += 1;
}

void dom_copy(Recipe *dst, const Recipe *src) {
    *dst = *src;
}

void dom_validate_policy(int length, int upper, int lower, int digits,
                         int symbols, StatusCode *status) {
    int classes = upper + lower + digits + symbols;
    if (classes == 0) {
        *status = ST_BAD_ARG;
    } else if (length < classes) {
        *status = ST_RANGE;
    } else {
        *status = ST_OK;
    }
}

StatusCode dom_build_recipe(const ParsedLine *parsed, Recipe *out) {
    memset(out, 0, sizeof(*out));
    StatusCode status = lex_parse_id(parsed, "id", true, out->rid);
    if (status != ST_OK) {
        return status;
    }
    int64_t number = 0;
    status = lex_parse_int(parsed, "len", 4, 128, true, 0, &number);
    if (status != ST_OK) {
        return status;
    }
    out->length = (int)number;
    status = lex_parse_bool(parsed, "upper", true, 0, &out->upper);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_bool(parsed, "lower", true, 0, &out->lower);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_bool(parsed, "digits", true, 0, &out->digits);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_bool(parsed, "symbols", true, 0, &out->symbols);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_bool(parsed, "ambiguous", true, 0, &out->ambiguous);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(parsed, "seed", 1, 2147483647, true, 0, &number);
    if (status != ST_OK) {
        return status;
    }
    out->seed = number;
    dom_validate_policy(out->length, out->upper, out->lower, out->digits,
                        out->symbols, &status);
    if (status == ST_OK) {
        out->version = 1;
    }
    return status;
}
