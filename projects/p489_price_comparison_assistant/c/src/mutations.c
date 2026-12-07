#include "app.h"

static void copy_text(char *dest, const char *src) {
    size_t len = strlen(src);
    if (len >= ID_MAX) {
        len = ID_MAX - 1;
    }
    memcpy(dest, src, len);
    dest[len] = '\0';
}

static bool numeric_fields(char tokens[TOK_COUNT][TOK_MAX], int offset, long long *slot) {
    long long base = 0;
    long long ship = 0;
    long long coupon = 0;
    long long stock = 0;
    long long rating = 0;
    if (!parse_int(tokens[offset], &base)) {
        return false;
    }
    if (!parse_int(tokens[offset + 1], &ship)) {
        return false;
    }
    if (!parse_int(tokens[offset + 2], &coupon)) {
        return false;
    }
    if (!parse_int(tokens[offset + 3], &stock)) {
        return false;
    }
    if (!parse_int(tokens[offset + 4], &rating)) {
        return false;
    }
    if (base < 1 || base > 99999999LL) {
        return false;
    }
    if (ship < 0 || ship > 9999999LL) {
        return false;
    }
    if (coupon < 0 || coupon > 9000) {
        return false;
    }
    if (stock < 0 || stock > 100000) {
        return false;
    }
    if (rating < 0 || rating > 500) {
        return false;
    }
    slot[0] = base;
    slot[1] = ship;
    slot[2] = coupon;
    slot[3] = stock;
    slot[4] = rating;
    return true;
}

static bool field_limits(const char *field, long long *low, long long *high) {
    if (strcmp(field, "base") == 0) {
        *low = 1;
        *high = 99999999LL;
        return true;
    }
    if (strcmp(field, "ship") == 0) {
        *low = 0;
        *high = 9999999LL;
        return true;
    }
    if (strcmp(field, "coupon") == 0) {
        *low = 0;
        *high = 9000;
        return true;
    }
    if (strcmp(field, "stock") == 0) {
        *low = 0;
        *high = 100000;
        return true;
    }
    if (strcmp(field, "rating") == 0) {
        *low = 0;
        *high = 500;
        return true;
    }
    return false;
}

int create_offer(Store *store, char tokens[TOK_COUNT][TOK_MAX], int n,
                 Record *rec, const char **err) {
    if (n != 9) {
        *err = "BAD_ARG";
        return 0;
    }
    if (!is_ident(tokens[1]) || !is_ident(tokens[2]) || !is_ident(tokens[3])) {
        *err = "BAD_ARG";
        return 0;
    }
    long long slot[5];
    if (!numeric_fields(tokens, 4, slot)) {
        *err = "BAD_ARG";
        return 0;
    }
    if (store_get(store, tokens[1]) != NULL) {
        *err = "DUP_ID";
        return 0;
    }
    if (store_full(store)) {
        *err = "TOO_MANY";
        return 0;
    }
    Offer offer;
    copy_text(offer.oid, tokens[1]);
    copy_text(offer.product, tokens[2]);
    copy_text(offer.retailer, tokens[3]);
    offer.base = slot[0];
    offer.ship = slot[1];
    offer.coupon = slot[2];
    offer.stock = slot[3];
    offer.rating = slot[4];
    store_put(store, &offer);
    rec->kind = 1;
    copy_text(rec->id, offer.oid);
    rec->has_before = false;
    return 1;
}

int set_field(Store *store, char tokens[TOK_COUNT][TOK_MAX], int n,
              Record *rec, const char **err) {
    if (n != 4) {
        *err = "BAD_ARG";
        return 0;
    }
    Offer *offer = store_get(store, tokens[1]);
    if (offer == NULL) {
        *err = "NO_ID";
        return 0;
    }
    long long low = 0;
    long long high = 0;
    if (!field_limits(tokens[2], &low, &high)) {
        *err = "BAD_FIELD";
        return 0;
    }
    long long value = 0;
    if (!parse_int(tokens[3], &value)) {
        *err = "BAD_ARG";
        return 0;
    }
    if (value < low || value > high) {
        *err = "BAD_ARG";
        return 0;
    }
    rec->kind = 2;
    copy_text(rec->id, offer->oid);
    rec->has_before = true;
    rec->before = *offer;
    if (strcmp(tokens[2], "base") == 0) {
        offer->base = value;
    } else if (strcmp(tokens[2], "ship") == 0) {
        offer->ship = value;
    } else if (strcmp(tokens[2], "coupon") == 0) {
        offer->coupon = value;
    } else if (strcmp(tokens[2], "stock") == 0) {
        offer->stock = value;
    } else {
        offer->rating = value;
    }
    return 1;
}

int replace_fields(Store *store, char tokens[TOK_COUNT][TOK_MAX], int n,
                   Record *rec, const char **err) {
    if (n != 7) {
        *err = "BAD_ARG";
        return 0;
    }
    Offer *offer = store_get(store, tokens[1]);
    if (offer == NULL) {
        *err = "NO_ID";
        return 0;
    }
    long long slot[5];
    if (!numeric_fields(tokens, 2, slot)) {
        *err = "BAD_ARG";
        return 0;
    }
    rec->kind = 2;
    copy_text(rec->id, offer->oid);
    rec->has_before = true;
    rec->before = *offer;
    offer->base = slot[0];
    offer->ship = slot[1];
    offer->coupon = slot[2];
    offer->stock = slot[3];
    offer->rating = slot[4];
    return 1;
}

int delete_offer(Store *store, char tokens[TOK_COUNT][TOK_MAX], int n,
                 Record *rec, const char **err) {
    if (n != 2) {
        *err = "BAD_ARG";
        return 0;
    }
    Offer removed;
    memset(&removed, 0, sizeof(Offer));
    if (!store_remove(store, tokens[1], &removed)) {
        *err = "NO_ID";
        return 0;
    }
    rec->kind = 3;
    copy_text(rec->id, removed.oid);
    rec->has_before = true;
    rec->before = removed;
    return 1;
}
