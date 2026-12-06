#include "app.h"

static char *lower_text(const char *text) {
    char *copy = copy_text(text);
    if (copy == NULL) {
        return NULL;
    }
    size_t index = 0;
    while (copy[index] != '\0') {
        if (copy[index] >= 'A' && copy[index] <= 'Z') {
            copy[index] = (char)(copy[index] - 'A' + 'a');
        }
        index += 1;
    }
    return copy;
}

int in_category(const Product *product, const char *category) {
    if (strcmp(category, "*") == 0) {
        return 1;
    }
    return strcmp(product->category, category) == 0;
}

int is_visible(const Product *product) {
    return product->stock > 0;
}

int collect_eligible(State *state, const char *category, Product **pool, int max) {
    int count = 0;
    int index = 0;
    while (index < state->count && count < max) {
        Product *product = state->items[index];
        if (in_category(product, category) && is_visible(product)) {
            pool[count] = product;
            count += 1;
        }
        index += 1;
    }
    return count;
}

int collect_search(State *state, const char *keyword, Product **pool, int max) {
    char *needle = lower_text(keyword);
    if (needle == NULL) {
        return 0;
    }
    int count = 0;
    int index = 0;
    while (index < state->count && count < max) {
        Product *product = state->items[index];
        if (is_visible(product)) {
            char *name = lower_text(product->name);
            if (name != NULL && strstr(name, needle) != NULL) {
                pool[count] = product;
                count += 1;
            }
            free(name);
        }
        index += 1;
    }
    free(needle);
    return count;
}

int collect_filter(State *state, const char *category, long long min_price, long long max_price,
                   long long min_rating, Product **pool, int max) {
    int count = 0;
    int index = 0;
    while (index < state->count && count < max) {
        Product *product = state->items[index];
        if (in_category(product, category) && is_visible(product)) {
            long long best = best_price(product);
            long long rating = effective_rating(product);
            if (best >= min_price && best <= max_price && rating >= min_rating) {
                pool[count] = product;
                count += 1;
            }
        }
        index += 1;
    }
    return count;
}

static int compare_offer_rows(const void *left, const void *right) {
    const OfferRow *a = (const OfferRow *)left;
    const OfferRow *b = (const OfferRow *)right;
    if (a->price != b->price) {
        return a->price < b->price ? -1 : 1;
    }
    return strcmp(a->retailer, b->retailer);
}

int collect_offers(const Product *product, OfferRow *rows, int max) {
    int count = 0;
    if (max <= 0) {
        return 0;
    }
    rows[count].retailer = "RET";
    rows[count].price = product->price;
    count += 1;
    int index = 0;
    while (index < product->offer_count && count < max) {
        rows[count].retailer = product->offers[index].retailer;
        rows[count].price = product->offers[index].price;
        count += 1;
        index += 1;
    }
    qsort(rows, (size_t)count, sizeof(OfferRow), compare_offer_rows);
    return count;
}

long long total_offers(State *state, const char *category) {
    long long total = 0;
    int index = 0;
    while (index < state->count) {
        Product *product = state->items[index];
        if (in_category(product, category) && is_visible(product)) {
            total += (long long)offer_count(product);
        }
        index += 1;
    }
    return total;
}
