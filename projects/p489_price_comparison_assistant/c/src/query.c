#include "app.h"

bool parse_filters(char tokens[TOK_COUNT][TOK_MAX], int n, Filters *out) {
    memset(out, 0, sizeof(Filters));
    if (n < 2 || n > 5) {
        return false;
    }
    if (!is_ident(tokens[1])) {
        return false;
    }
    out->ok = true;
    memcpy(out->product, tokens[1], strlen(tokens[1]) + 1);
    if (n >= 3 && strcmp(tokens[2], "-") != 0) {
        long long value = 0;
        if (!parse_int(tokens[2], &value)) {
            return false;
        }
        if (value < 0 || value > 99999999LL) {
            return false;
        }
        out->has_max = true;
        out->max_total = value;
    }
    if (n >= 4 && strcmp(tokens[3], "-") != 0) {
        long long value = 0;
        if (!parse_int(tokens[3], &value)) {
            return false;
        }
        if (value < 0 || value > 500) {
            return false;
        }
        out->has_min = true;
        out->min_rating = value;
    }
    if (n >= 5 && strcmp(tokens[4], "-") != 0) {
        if (!is_ident(tokens[4])) {
            return false;
        }
        out->has_retailer = true;
        memcpy(out->retailer, tokens[4], strlen(tokens[4]) + 1);
    }
    return true;
}

bool offer_matches(const Offer *offer, const Filters *filters) {
    if (!offer_buyable(offer)) {
        return false;
    }
    if (filters->has_max && offer_total(offer) > filters->max_total) {
        return false;
    }
    if (filters->has_min && offer->rating < filters->min_rating) {
        return false;
    }
    if (filters->has_retailer && strcmp(offer->retailer, filters->retailer) != 0) {
        return false;
    }
    return true;
}

int collect_offers(const Store *store, const Filters *filters, Offer *out, int max) {
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        const Offer *offer = &store->items[i];
        if (strcmp(offer->product, filters->product) != 0) {
            continue;
        }
        if (!offer_matches(offer, filters)) {
            continue;
        }
        if (count >= max) {
            break;
        }
        out[count] = *offer;
        count += 1;
    }
    return count;
}

void format_offer(const Offer *offer, char *buf, size_t len) {
    snprintf(buf, len, "OFFER %s %s %s %lld %lld %lld %lld",
             offer->oid, offer->product, offer->retailer,
             offer_total(offer), offer->rating, offer->stock, offer->coupon);
}
