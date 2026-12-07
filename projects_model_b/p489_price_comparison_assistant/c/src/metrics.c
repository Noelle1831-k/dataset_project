#include "common.h"

static int met_value_compare(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int64_t met_mean(const int64_t *values, size_t count)
{
    int64_t total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *values, size_t count)
{
    return values[(count - 1) / 2];
}

int64_t met_p90(const int64_t *values, size_t count)
{
    size_t index = (9 * count + 9) / 10 - 1;
    return values[index];
}

int64_t met_average_rating(const Offer *offers, size_t count)
{
    int64_t total = 0;
    for (size_t i = 0; i < count; i++) {
        total += offers[i].rating;
    }
    return total / (int64_t)count;
}

int64_t met_outliers(const int64_t *values, size_t count)
{
    int64_t threshold = 2 * met_median(values, count);
    int64_t outliers = 0;
    for (size_t i = 0; i < count; i++) {
        if (values[i] > threshold) {
            outliers++;
        }
    }
    return outliers;
}

StatusCode met_report(const Registry *reg, char tokens[][LEX_TOKEN_MAX], size_t count)
{
    if (count > 1) {
        return ST_SYNTAX;
    }
    bool has_product = false;
    const char *product_id = NULL;
    if (count == 1) {
        char key[LEX_TOKEN_MAX];
        char raw[LEX_TOKEN_MAX];
        if (!lex_split_pair(tokens[0], key, sizeof(key), raw, sizeof(raw))) {
            return ST_SYNTAX;
        }
        if (strcmp(key, "product") != 0 || !lex_valid_ident(raw, PRODUCT_ID_MAX)) {
            return ST_BAD_ARG;
        }
        has_product = true;
        product_id = raw;
    }
    Offer *offers = NULL;
    size_t offer_count = 0;
    if (has_product) {
        offer_count = reg_for_product(reg, product_id, &offers);
    } else {
        offer_count = reg_all(reg, &offers);
    }
    if (offer_count == 0) {
        reg_free_offers(offers);
        return ST_EMPTY;
    }
    int64_t *landed = (int64_t *)malloc(offer_count * sizeof(int64_t));
    if (landed == NULL) {
        reg_free_offers(offers);
        return ST_BAD_ARG;
    }
    size_t instock = 0;
    for (size_t i = 0; i < offer_count; i++) {
        landed[i] = dom_landed(&offers[i]);
        if (offers[i].stock > 0) {
            instock++;
        }
    }
    qsort(landed, offer_count, sizeof(int64_t), met_value_compare);
    Counts totals = reg_counts(offers, offer_count);
    printf("REPORT scope=%s offers=%zu products=%zu retailers=%zu instock=%zu"
           " mean_landed=%" PRId64 " median_landed=%" PRId64
           " p90_landed=%" PRId64 " min_landed=%" PRId64 " max_landed=%" PRId64
           " avg_rating=%" PRId64 " outliers=%" PRId64 "\n",
           has_product ? product_id : "all", offer_count, totals.products,
           totals.retailers, instock, met_mean(landed, offer_count),
           met_median(landed, offer_count), met_p90(landed, offer_count),
           landed[0], landed[offer_count - 1],
           met_average_rating(offers, offer_count),
           met_outliers(landed, offer_count));
    free(landed);
    reg_free_offers(offers);
    return ST_OK;
}
