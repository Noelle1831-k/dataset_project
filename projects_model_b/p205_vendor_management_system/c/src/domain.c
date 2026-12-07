#include "common.h"

void dom_init(Vendor *vendor) {
    memset(vendor, 0, sizeof(Vendor));
    (void)snprintf(vendor->status, VSTAT_LEN, "%s", DOM_STATUS_ACTIVE);
    vendor->tier = DOM_TIER_MIN;
}

void dom_free(Vendor *vendor) {
    free(vendor->scores);
    vendor->scores = NULL;
    vendor->score_count = 0;
    vendor->score_cap = 0;
}

void dom_clone(const Vendor *src, Vendor *dst) {
    *dst = *src;
    dst->scores = NULL;
    dst->score_count = 0;
    dst->score_cap = 0;
    if (src->score_count > 0) {
        dst->scores = (int *)malloc(sizeof(int) * (size_t)src->score_count);
        if (dst->scores == NULL) {
            return;
        }
        memcpy(dst->scores, src->scores, sizeof(int) * (size_t)src->score_count);
        dst->score_count = src->score_count;
        dst->score_cap = src->score_count;
    }
}

void dom_push_score(Vendor *vendor, int score) {
    if (vendor->score_count >= vendor->score_cap) {
        int next_cap = vendor->score_cap == 0 ? 8 : vendor->score_cap * 2;
        int *next = (int *)realloc(vendor->scores, sizeof(int) * (size_t)next_cap);
        if (next == NULL) {
            return;
        }
        vendor->scores = next;
        vendor->score_cap = next_cap;
    }
    vendor->scores[vendor->score_count] = score;
    vendor->score_count += 1;
}

int64_t dom_perf(const Vendor *vendor) {
    int64_t total = 0;
    int index;
    if (vendor->score_count == 0) {
        return 0;
    }
    for (index = 0; index < vendor->score_count; index += 1) {
        total += (int64_t)vendor->scores[index];
    }
    return total / (int64_t)vendor->score_count;
}

int dom_tier_risk(int tier) {
    switch (tier) {
        case 1:
            return 5;
        case 2:
            return 12;
        case 3:
            return 20;
        case 4:
            return 30;
        default:
            return 0;
    }
}

int64_t dom_risk(const Vendor *vendor) {
    int64_t spend_index = vendor->spend / 50000;
    int64_t penalty;
    int64_t raw;
    if (spend_index > 30) {
        spend_index = 30;
    }
    penalty = ((int64_t)DOM_SCORE_MAX - dom_perf(vendor)) / 4;
    raw = (int64_t)dom_tier_risk(vendor->tier) + spend_index + penalty;
    if (raw > 100) {
        return 100;
    }
    return raw;
}

bool dom_valid_status(const char *status) {
    return strcmp(status, DOM_STATUS_ACTIVE) == 0 || strcmp(status, DOM_STATUS_PROBATION) == 0
        || strcmp(status, DOM_STATUS_SUSPENDED) == 0;
}

int dom_status_index(const char *status) {
    if (strcmp(status, DOM_STATUS_ACTIVE) == 0) {
        return 0;
    }
    if (strcmp(status, DOM_STATUS_PROBATION) == 0) {
        return 1;
    }
    return 2;
}

bool dom_rating_blocked(const char *status) {
    return strcmp(status, DOM_STATUS_SUSPENDED) == 0;
}

const char *dom_next_status(const char *current, int score, int64_t spend,
                            const int *scores, int score_count) {
    int low_count = 0;
    int index;
    for (index = 0; index < score_count; index += 1) {
        if (scores[index] < 40) {
            low_count += 1;
        }
    }
    if (low_count >= 2 && spend >= 100000) {
        return DOM_STATUS_SUSPENDED;
    }
    if (score < 40) {
        return DOM_STATUS_PROBATION;
    }
    if (strcmp(current, DOM_STATUS_PROBATION) == 0 && score >= 60) {
        return DOM_STATUS_ACTIVE;
    }
    return current;
}

bool dom_is_update_field(const char *key) {
    return strcmp(key, "name") == 0 || strcmp(key, "tier") == 0 || strcmp(key, "category") == 0
        || strcmp(key, "spend") == 0 || strcmp(key, "status") == 0 || strcmp(key, "reason") == 0;
}
