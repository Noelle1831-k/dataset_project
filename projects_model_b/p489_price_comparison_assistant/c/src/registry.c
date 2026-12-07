#include "common.h"

static bool reg_reserve(Registry *reg, size_t needed)
{
    if (needed <= reg->cap) {
        return true;
    }
    size_t next = reg->cap == 0 ? 8 : reg->cap * 2;
    while (next < needed) {
        next *= 2;
    }
    Offer *grown = (Offer *)realloc(reg->items, next * sizeof(Offer));
    if (grown == NULL) {
        return false;
    }
    reg->items = grown;
    reg->cap = next;
    return true;
}

void reg_init(Registry *reg)
{
    reg->items = NULL;
    reg->len = 0;
    reg->cap = 0;
}

void reg_free(Registry *reg)
{
    free(reg->items);
    reg->items = NULL;
    reg->len = 0;
    reg->cap = 0;
}

bool reg_has(const Registry *reg, const char *offer_id)
{
    for (size_t i = 0; i < reg->len; i++) {
        if (strcmp(reg->items[i].offer_id, offer_id) == 0) {
            return true;
        }
    }
    return false;
}

Offer *reg_find(Registry *reg, const char *offer_id)
{
    for (size_t i = 0; i < reg->len; i++) {
        if (strcmp(reg->items[i].offer_id, offer_id) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const Offer *offer)
{
    if (!reg_reserve(reg, reg->len + 1)) {
        return false;
    }
    reg->items[reg->len] = *offer;
    reg->len++;
    return true;
}

bool reg_save(Registry *reg, const Offer *offer)
{
    Offer *found = reg_find(reg, offer->offer_id);
    if (found == NULL) {
        return false;
    }
    *found = *offer;
    return true;
}

bool reg_remove(Registry *reg, const char *offer_id)
{
    for (size_t i = 0; i < reg->len; i++) {
        if (strcmp(reg->items[i].offer_id, offer_id) != 0) {
            continue;
        }
        if (i + 1 < reg->len) {
            memmove(&reg->items[i], &reg->items[i + 1],
                    (reg->len - i - 1) * sizeof(Offer));
        }
        reg->len--;
        return true;
    }
    return false;
}

size_t reg_size(const Registry *reg)
{
    return reg->len;
}

static int reg_id_compare(const void *left, const void *right)
{
    const Offer *a = (const Offer *)left;
    const Offer *b = (const Offer *)right;
    return strcmp(a->offer_id, b->offer_id);
}

size_t reg_all(const Registry *reg, Offer **out)
{
    *out = NULL;
    if (reg->len == 0) {
        return 0;
    }
    Offer *copy = (Offer *)malloc(reg->len * sizeof(Offer));
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, reg->items, reg->len * sizeof(Offer));
    qsort(copy, reg->len, sizeof(Offer), reg_id_compare);
    *out = copy;
    return reg->len;
}

size_t reg_for_product(const Registry *reg, const char *product_id, Offer **out)
{
    Offer *all = NULL;
    size_t count = reg_all(reg, &all);
    size_t kept = 0;
    for (size_t i = 0; i < count; i++) {
        if (strcmp(all[i].product_id, product_id) == 0) {
            all[kept++] = all[i];
        }
    }
    if (kept == 0) {
        free(all);
        all = NULL;
    }
    *out = all;
    return kept;
}

Snapshot reg_snapshot(const Registry *reg)
{
    Snapshot snapshot;
    snapshot.len = reg_all(reg, &snapshot.items);
    return snapshot;
}

void reg_restore(Registry *reg, const Snapshot *snapshot)
{
    Offer *copy = NULL;
    if (snapshot->len > 0) {
        copy = (Offer *)malloc(snapshot->len * sizeof(Offer));
        if (copy == NULL) {
            return;
        }
        memcpy(copy, snapshot->items, snapshot->len * sizeof(Offer));
    }
    free(reg->items);
    reg->items = copy;
    reg->len = snapshot->len;
    reg->cap = snapshot->len;
}

Counts reg_counts(const Offer *offers, size_t count)
{
    Counts counts = {0, 0};
    for (size_t i = 0; i < count; i++) {
        bool seen_product = false;
        bool seen_retailer = false;
        for (size_t j = 0; j < i; j++) {
            if (strcmp(offers[i].product_id, offers[j].product_id) == 0) {
                seen_product = true;
            }
            if (strcmp(offers[i].retailer, offers[j].retailer) == 0) {
                seen_retailer = true;
            }
        }
        if (!seen_product) {
            counts.products++;
        }
        if (!seen_retailer) {
            counts.retailers++;
        }
    }
    return counts;
}

void reg_free_offers(Offer *offers)
{
    free(offers);
}
