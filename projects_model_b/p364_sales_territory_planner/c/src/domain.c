#include "common.h"

static bool in_range(int64_t value, int64_t low, int64_t high) {
    return value >= low && value <= high;
}

static void copy_name(char *target, size_t cap, const char *source) {
    size_t length = strlen(source);
    if (length >= cap) length = cap - 1;
    memcpy(target, source, length);
    target[length] = '\0';
}

StatusCode dom_make(Territory *out, const char *id, const char *region,
                    const char *segment, const char *product, int64_t quota,
                    const char *rep, int64_t revenue, int64_t customers,
                    int64_t share) {
    if (!in_range(quota, 0, VALUE_MAX) || !in_range(revenue, 0, VALUE_MAX)
        || !in_range(customers, 0, VALUE_MAX) || !in_range(share, 0, 10000)) {
        return ST_RANGE;
    }
    memset(out, 0, sizeof(*out));
    copy_name(out->id, sizeof(out->id), id);
    copy_name(out->region, sizeof(out->region), region);
    copy_name(out->segment, sizeof(out->segment), segment);
    copy_name(out->product, sizeof(out->product), product);
    copy_name(out->rep, sizeof(out->rep), rep);
    out->quota = quota;
    out->revenue = revenue;
    out->customers = customers;
    out->share = share;
    return ST_OK;
}

StatusCode dom_set_field(Territory *entity, const char *key, int64_t value) {
    if (strcmp(key, "quota") == 0) {
        if (!in_range(value, 0, VALUE_MAX)) return ST_RANGE;
        entity->quota = value;
    } else if (strcmp(key, "revenue") == 0) {
        if (!in_range(value, 0, VALUE_MAX)) return ST_RANGE;
        entity->revenue = value;
    } else if (strcmp(key, "customers") == 0) {
        if (!in_range(value, 0, VALUE_MAX)) return ST_RANGE;
        entity->customers = value;
    } else if (strcmp(key, "share") == 0) {
        if (!in_range(value, 0, 10000)) return ST_RANGE;
        entity->share = value;
    } else {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

void dom_set_rep(Territory *entity, const char *rep) {
    copy_name(entity->rep, sizeof(entity->rep), rep);
}

int64_t dom_attainment(const Territory *entity) {
    if (entity->quota <= 0) return 0;
    int64_t value = (entity->revenue * 10000LL) / entity->quota;
    return value > 10000LL ? 10000LL : value;
}

int64_t dom_customer_bps(const Territory *entity) {
    int64_t value = entity->customers * 100LL;
    return value > 10000LL ? 10000LL : value;
}

int64_t dom_score(const Territory *entity) {
    return (dom_attainment(entity) * 50 + entity->share * 25
            + dom_customer_bps(entity) * 25) / 100;
}

const char *dom_coverage(int64_t score) {
    if (score < 4000) return "LOW";
    if (score >= 7000) return "STRONG";
    return "BALANCED";
}
