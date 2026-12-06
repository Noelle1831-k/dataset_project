#include "app.h"

long long composite_score(const Product *product) {
    long long effective = effective_rating(product);
    long long review_avg = review_avg_bp(product);
    long long best = best_price(product);
    long long bonus = 1000 - best / 50;
    if (bonus < 0) {
        bonus = 0;
    }
    long long buzz = (long long)product->reviews * 20;
    if (buzz > 2000) {
        buzz = 2000;
    }
    return effective * 4 + review_avg * 3 + buzz + bonus;
}

static int compare_search(const void *left, const void *right) {
    const Product *a = *(const Product *const *)left;
    const Product *b = *(const Product *const *)right;
    long long left_rating = effective_rating(a);
    long long right_rating = effective_rating(b);
    if (left_rating != right_rating) {
        return left_rating > right_rating ? -1 : 1;
    }
    long long left_price = best_price(a);
    long long right_price = best_price(b);
    if (left_price != right_price) {
        return left_price < right_price ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int compare_filter(const void *left, const void *right) {
    const Product *a = *(const Product *const *)left;
    const Product *b = *(const Product *const *)right;
    long long left_price = best_price(a);
    long long right_price = best_price(b);
    if (left_price != right_price) {
        return left_price < right_price ? -1 : 1;
    }
    long long left_rating = effective_rating(a);
    long long right_rating = effective_rating(b);
    if (left_rating != right_rating) {
        return left_rating > right_rating ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int compare_top(const void *left, const void *right) {
    const Product *a = *(const Product *const *)left;
    const Product *b = *(const Product *const *)right;
    long long left_score = composite_score(a);
    long long right_score = composite_score(b);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    if (a->reviews != b->reviews) {
        return a->reviews > b->reviews ? -1 : 1;
    }
    long long left_price = best_price(a);
    long long right_price = best_price(b);
    if (left_price != right_price) {
        return left_price < right_price ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void search_order(Product **pool, int count) {
    qsort(pool, (size_t)count, sizeof(Product *), compare_search);
}

void filter_order(Product **pool, int count) {
    qsort(pool, (size_t)count, sizeof(Product *), compare_filter);
}

int top_products(State *state, long long limit, const char *category, Product **out, int max) {
    int count = collect_eligible(state, category, out, max);
    qsort(out, (size_t)count, sizeof(Product *), compare_top);
    if ((long long)count > limit) {
        return (int)limit;
    }
    return count;
}
