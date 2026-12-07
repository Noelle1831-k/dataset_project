#include "common.h"

static bool ops_range(const char *key, int64_t *low, int64_t *high, int *slot)
{
    if (strcmp(key, "price") == 0) {
        *low = PRICE_MIN;
        *high = PRICE_MAX;
        *slot = 0;
        return true;
    }
    if (strcmp(key, "shipping") == 0) {
        *low = SHIP_MIN;
        *high = SHIP_MAX;
        *slot = 1;
        return true;
    }
    if (strcmp(key, "stock") == 0) {
        *low = STOCK_MIN;
        *high = STOCK_MAX;
        *slot = 2;
        return true;
    }
    if (strcmp(key, "rating") == 0) {
        *low = RATING_MIN;
        *high = RATING_MAX;
        *slot = 3;
        return true;
    }
    return false;
}

static void ops_apply(Offer *offer, int slot, int64_t value)
{
    if (slot == 0) {
        offer->price = value;
    } else if (slot == 1) {
        offer->shipping = value;
    } else if (slot == 2) {
        offer->stock = value;
    } else {
        offer->rating = value;
    }
}

StatusCode ops_register(Registry *reg, Journal *journal,
                        char tokens[][LEX_TOKEN_MAX], size_t count)
{
    if (count != 7) {
        return ST_SYNTAX;
    }
    Offer offer;
    StatusCode status = dom_build_offer(tokens, count, &offer);
    if (status != ST_OK) {
        return status;
    }
    if (reg_has(reg, offer.offer_id)) {
        return ST_DUP;
    }
    if (!jrn_capture(journal, reg)) {
        return ST_BAD_ARG;
    }
    if (!reg_add(reg, &offer)) {
        return ST_BAD_ARG;
    }
    printf("OK REGISTER offer=%s landed=%" PRId64 " score=%" PRId64
           " rev=%" PRId64 "\n",
           offer.offer_id, dom_landed(&offer), dom_score(&offer), offer.rev);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal,
                      char tokens[][LEX_TOKEN_MAX], size_t count)
{
    if (count < 2) {
        return ST_SYNTAX;
    }
    const char *offer_id = tokens[0];
    if (!lex_valid_ident(offer_id, OFFER_ID_MAX)) {
        return ST_BAD_ARG;
    }
    Offer *current = reg_find(reg, offer_id);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    Offer pending = *current;
    bool seen[4] = {false, false, false, false};
    for (size_t i = 1; i < count; i++) {
        char key[LEX_TOKEN_MAX];
        char raw[LEX_TOKEN_MAX];
        if (!lex_split_pair(tokens[i], key, sizeof(key), raw, sizeof(raw))) {
            return ST_SYNTAX;
        }
        int64_t low = 0;
        int64_t high = 0;
        int slot = 0;
        if (!ops_range(key, &low, &high, &slot) || seen[slot]) {
            return ST_BAD_ARG;
        }
        seen[slot] = true;
        int64_t value = 0;
        if (dom_parse_bounded(raw, low, high, &value) != ST_OK) {
            return ST_BAD_ARG;
        }
        ops_apply(&pending, slot, value);
    }
    pending.rev++;
    if (!jrn_capture(journal, reg)) {
        return ST_BAD_ARG;
    }
    if (!reg_save(reg, &pending)) {
        return ST_NOT_FOUND;
    }
    printf("OK UPDATE offer=%s landed=%" PRId64 " score=%" PRId64
           " rev=%" PRId64 "\n",
           pending.offer_id, dom_landed(&pending), dom_score(&pending), pending.rev);
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal,
                      char tokens[][LEX_TOKEN_MAX], size_t count)
{
    if (count != 1) {
        return ST_SYNTAX;
    }
    const char *offer_id = tokens[0];
    if (!lex_valid_ident(offer_id, OFFER_ID_MAX)) {
        return ST_BAD_ARG;
    }
    if (!reg_has(reg, offer_id)) {
        return ST_NOT_FOUND;
    }
    if (!jrn_capture(journal, reg)) {
        return ST_BAD_ARG;
    }
    reg_remove(reg, offer_id);
    printf("OK REMOVE offer=%s remaining=%zu\n", offer_id, reg_size(reg));
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal,
                        char tokens[][LEX_TOKEN_MAX], size_t count)
{
    if (count != 1) {
        return ST_SYNTAX;
    }
    int64_t steps = 0;
    if (!lex_parse_int(tokens[0], &steps)) {
        return ST_BAD_ARG;
    }
    if (steps < 1 || steps > (int64_t)jrn_count(journal)) {
        return ST_HISTORY;
    }
    size_t remaining = 0;
    StatusCode status = jrn_rollback(journal, reg, steps, &remaining);
    if (status != ST_OK) {
        return status;
    }
    printf("OK ROLLBACK steps=%" PRId64 " offers=%zu\n", steps, remaining);
    return ST_OK;
}
