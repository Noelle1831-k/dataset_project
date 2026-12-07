#include "common.h"

static int srch_order_offers(const Offer *left, const Offer *right, SortMode mode, bool desc)
{
    int64_t a = 0;
    int64_t b = 0;
    if (mode == SORT_LANDED) {
        a = dom_landed(left);
        b = dom_landed(right);
    } else if (mode == SORT_SCORE) {
        a = dom_score(left);
        b = dom_score(right);
    } else if (mode == SORT_RATING) {
        a = left->rating;
        b = right->rating;
    } else {
        a = left->stock;
        b = right->stock;
    }
    if (a != b) {
        int order = a > b ? 1 : -1;
        return desc ? -order : order;
    }
    int64_t left_score = dom_score(left);
    int64_t right_score = dom_score(right);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    int64_t left_landed = dom_landed(left);
    int64_t right_landed = dom_landed(right);
    if (left_landed != right_landed) {
        return left_landed < right_landed ? -1 : 1;
    }
    if (left->rating != right->rating) {
        return left->rating > right->rating ? -1 : 1;
    }
    if (left->stock != right->stock) {
        return left->stock > right->stock ? -1 : 1;
    }
    return strcmp(left->offer_id, right->offer_id);
}

static void srch_sort(Offer *offers, size_t count, SortMode mode, bool desc)
{
    for (size_t i = 1; i < count; i++) {
        Offer key = offers[i];
        size_t j = i;
        while (j > 0 && srch_order_offers(&offers[j - 1], &key, mode, desc) > 0) {
            offers[j] = offers[j - 1];
            j--;
        }
        offers[j] = key;
    }
}

static bool srch_sort_mode(const char *raw, SortMode *mode)
{
    if (strcmp(raw, "landed") == 0) {
        *mode = SORT_LANDED;
    } else if (strcmp(raw, "score") == 0) {
        *mode = SORT_SCORE;
    } else if (strcmp(raw, "rating") == 0) {
        *mode = SORT_RATING;
    } else if (strcmp(raw, "stock") == 0) {
        *mode = SORT_STOCK;
    } else {
        return false;
    }
    return true;
}

static StatusCode srch_parse_filter(char tokens[][LEX_TOKEN_MAX], size_t count,
                                    FilterOptions *options)
{
    bool seen_retailer = false;
    bool seen_max = false;
    bool seen_min = false;
    bool seen_stock = false;
    bool seen_sort = false;
    bool seen_desc = false;
    for (size_t i = 0; i < count; i++) {
        char key[LEX_TOKEN_MAX];
        char raw[LEX_TOKEN_MAX];
        if (!lex_split_pair(tokens[i], key, sizeof(key), raw, sizeof(raw))) {
            return ST_SYNTAX;
        }
        if (strcmp(key, "retailer") == 0) {
            if (seen_retailer || !lex_valid_ident(raw, RETAILER_MAX)) {
                return ST_BAD_ARG;
            }
            seen_retailer = true;
            options->has_retailer = true;
            memcpy(options->retailer, raw, strlen(raw) + 1);
        } else if (strcmp(key, "max_landed") == 0) {
            if (seen_max || dom_parse_bounded(raw, 0, INT64_C(110000000),
                                              &options->max_landed) != ST_OK) {
                return ST_BAD_ARG;
            }
            seen_max = true;
            options->has_max_landed = true;
        } else if (strcmp(key, "min_rating") == 0) {
            if (seen_min || dom_parse_bounded(raw, RATING_MIN, RATING_MAX,
                                              &options->min_rating) != ST_OK) {
                return ST_BAD_ARG;
            }
            seen_min = true;
            options->has_min_rating = true;
        } else if (strcmp(key, "in_stock") == 0) {
            int64_t value = 0;
            if (seen_stock || dom_parse_bounded(raw, 0, 1, &value) != ST_OK) {
                return ST_BAD_ARG;
            }
            seen_stock = true;
            options->in_stock = (int)value;
        } else if (strcmp(key, "sort") == 0) {
            if (seen_sort || !srch_sort_mode(raw, &options->sort_mode)) {
                return ST_BAD_ARG;
            }
            seen_sort = true;
        } else if (strcmp(key, "desc") == 0) {
            int64_t value = 0;
            if (seen_desc || dom_parse_bounded(raw, 0, 1, &value) != ST_OK) {
                return ST_BAD_ARG;
            }
            seen_desc = true;
            options->desc = value == 1;
        } else {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode srch_filter(const Registry *reg, char tokens[][LEX_TOKEN_MAX], size_t count)
{
    if (count < 1) {
        return ST_SYNTAX;
    }
    const char *product_id = tokens[0];
    if (!lex_valid_ident(product_id, PRODUCT_ID_MAX)) {
        return ST_BAD_ARG;
    }
    FilterOptions options;
    memset(&options, 0, sizeof(options));
    options.in_stock = -1;
    options.sort_mode = SORT_LANDED;
    StatusCode status = srch_parse_filter(tokens + 1, count - 1, &options);
    if (status != ST_OK) {
        return status;
    }
    Offer *bucket = NULL;
    size_t bucket_count = reg_for_product(reg, product_id, &bucket);
    size_t kept = 0;
    for (size_t i = 0; i < bucket_count; i++) {
        const Offer *offer = &bucket[i];
        if (options.has_retailer && strcmp(offer->retailer, options.retailer) != 0) {
            continue;
        }
        if (options.has_max_landed && dom_landed(offer) > options.max_landed) {
            continue;
        }
        if (options.has_min_rating && offer->rating < options.min_rating) {
            continue;
        }
        if (options.in_stock >= 0 && (offer->stock > 0) != (options.in_stock == 1)) {
            continue;
        }
        bucket[kept++] = *offer;
    }
    if (kept == 0) {
        reg_free_offers(bucket);
        return ST_EMPTY;
    }
    srch_sort(bucket, kept, options.sort_mode, options.desc);
    printf("FILTER product=%s matched=%zu\n", product_id, kept);
    for (size_t i = 0; i < kept; i++) {
        char line[512];
        dom_format_offer(&bucket[i], line, sizeof(line));
        printf("%s\n", line);
    }
    reg_free_offers(bucket);
    return ST_OK;
}

StatusCode srch_compare(const Registry *reg, char tokens[][LEX_TOKEN_MAX], size_t count)
{
    if (count < 1) {
        return ST_SYNTAX;
    }
    const char *product_id = tokens[0];
    if (!lex_valid_ident(product_id, PRODUCT_ID_MAX)) {
        return ST_BAD_ARG;
    }
    int64_t limit = 5;
    bool seen_limit = false;
    for (size_t i = 1; i < count; i++) {
        char key[LEX_TOKEN_MAX];
        char raw[LEX_TOKEN_MAX];
        if (!lex_split_pair(tokens[i], key, sizeof(key), raw, sizeof(raw))) {
            return ST_SYNTAX;
        }
        if (strcmp(key, "limit") != 0 || seen_limit) {
            return ST_BAD_ARG;
        }
        seen_limit = true;
        if (dom_parse_bounded(raw, 1, 50, &limit) != ST_OK) {
            return ST_BAD_ARG;
        }
    }
    Offer *offers = NULL;
    size_t total = reg_for_product(reg, product_id, &offers);
    if (total == 0) {
        reg_free_offers(offers);
        return ST_EMPTY;
    }
    int64_t worst = 0;
    for (size_t i = 0; i < total; i++) {
        int64_t landed = dom_landed(&offers[i]);
        if (landed > worst) {
            worst = landed;
        }
    }
    srch_sort(offers, total, SORT_SCORE, true);
    size_t shown = total < (size_t)limit ? total : (size_t)limit;
    printf("COMPARE product=%s matched=%zu ranked=%zu best=%s best_landed=%" PRId64
           " best_score=%" PRId64 " savings=%" PRId64 "\n",
           product_id, total, shown, offers[0].offer_id, dom_landed(&offers[0]),
           dom_score(&offers[0]), worst - dom_landed(&offers[0]));
    for (size_t i = 0; i < shown; i++) {
        printf("RANK pos=%zu offer=%s landed=%" PRId64 " score=%" PRId64 "\n",
               i + 1, offers[i].offer_id, dom_landed(&offers[i]),
               dom_score(&offers[i]));
    }
    reg_free_offers(offers);
    return ST_OK;
}
