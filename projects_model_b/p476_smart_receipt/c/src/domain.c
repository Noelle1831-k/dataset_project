#include "common.h"

const char *const CATEGORY_ORDER[5] = {"FOOD", "TRAVEL", "OFFICE", "UTILITY", "OTHER"};

static bool all_allowed(const TokenList *tokens, const char *const allowed[], int count) {
    int token_index;
    for (token_index = 0; token_index < tokens->count; token_index++) {
        int allowed_index;
        bool found = false;
        for (allowed_index = 0; allowed_index < count; allowed_index++) {
            if (strcmp(tokens->items[token_index].key, allowed[allowed_index]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

StatusCode dom_build(const TokenList *tokens, Receipt *out) {
    static const char *const required[5] = {"id", "merchant", "category", "amount", "date"};
    const char *identifier = lex_get(tokens, "id");
    const char *merchant = lex_get(tokens, "merchant");
    const char *category = lex_get(tokens, "category");
    const char *amount = lex_get(tokens, "amount");
    const char *date = lex_get(tokens, "date");
    int64_t parsed_amount;
    int64_t parsed_date;
    StatusCode status;
    if (identifier == NULL || merchant == NULL || category == NULL ||
        amount == NULL || date == NULL) {
        return ST_BAD_ARG;
    }
    if (!all_allowed(tokens, required, 5)) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    status = lex_validate_id(identifier, out->id, sizeof(out->id));
    if (status != ST_OK) {
        return status;
    }
    status = lex_validate_merchant(merchant, out->merchant, sizeof(out->merchant));
    if (status != ST_OK) {
        return status;
    }
    status = lex_category(category, out->category, sizeof(out->category));
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_i64(amount, 0, INT64_C(100000000), &parsed_amount);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_i64(date, INT64_C(20000101), INT64_C(21001231), &parsed_date);
    if (status != ST_OK || !lex_valid_date(parsed_date)) {
        return ST_BAD_ARG;
    }
    out->amount = parsed_amount;
    out->date = (int32_t)parsed_date;
    return ST_OK;
}

StatusCode dom_update(const Receipt *base, const TokenList *tokens, Receipt *out) {
    static const char *const allowed[5] = {"id", "merchant", "category", "amount", "date"};
    const char *identifier = lex_get(tokens, "id");
    bool has_change = false;
    const char *value;
    StatusCode status;
    if (identifier == NULL) {
        return ST_BAD_ARG;
    }
    if (!all_allowed(tokens, allowed, 5)) {
        return ST_BAD_ARG;
    }
    if (strcmp(identifier, base->id) != 0) {
        return ST_BAD_ARG;
    }
    if (lex_get(tokens, "merchant") != NULL) has_change = true;
    if (lex_get(tokens, "category") != NULL) has_change = true;
    if (lex_get(tokens, "amount") != NULL) has_change = true;
    if (lex_get(tokens, "date") != NULL) has_change = true;
    if (!has_change) {
        return ST_BAD_ARG;
    }
    *out = *base;
    value = lex_get(tokens, "merchant");
    if (value != NULL) {
        status = lex_validate_merchant(value, out->merchant, sizeof(out->merchant));
        if (status != ST_OK) return status;
    }
    value = lex_get(tokens, "category");
    if (value != NULL) {
        status = lex_category(value, out->category, sizeof(out->category));
        if (status != ST_OK) return status;
    }
    value = lex_get(tokens, "amount");
    if (value != NULL) {
        status = lex_parse_i64(value, 0, INT64_C(100000000), &out->amount);
        if (status != ST_OK) return status;
    }
    value = lex_get(tokens, "date");
    if (value != NULL) {
        int64_t parsed_date;
        status = lex_parse_i64(value, INT64_C(20000101), INT64_C(21001231), &parsed_date);
        if (status != ST_OK || !lex_valid_date(parsed_date)) {
            return ST_BAD_ARG;
        }
        out->date = (int32_t)parsed_date;
    }
    return ST_OK;
}

int dom_category_index(const char *category) {
    int index;
    for (index = 0; index < 5; index++) {
        if (strcmp(category, CATEGORY_ORDER[index]) == 0) {
            return index;
        }
    }
    return -1;
}

void dom_money(int64_t cents, char *out, size_t cap) {
    snprintf(out, cap, "%" PRId64 ".%02" PRId64, cents / 100, cents % 100);
}

void dom_line(const Receipt *receipt, char *out, size_t cap) {
    char money[32];
    dom_money(receipt->amount, money, sizeof(money));
    snprintf(out, cap, "REC id=%s merchant=%s category=%s amount=%s date=%" PRId32,
             receipt->id, receipt->merchant, receipt->category, money, receipt->date);
}
