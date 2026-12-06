#include "app.h"

void apply_add(State *state, char **tokens, int count, char *out, size_t cap) {
    if (!require_arity(tokens, count, 7)) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    const char *error = NULL;
    long long price = parse_bounded(tokens[4], 0, MAX_PRICE, &error);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    long long rating = parse_bounded(tokens[5], 0, MAX_RATING, &error);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    long long stock = parse_bounded(tokens[6], 0, MAX_STOCK, &error);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    if (has_product(state, tokens[1])) {
        snprintf(out, cap, "ERR DUP");
        return;
    }
    record_action(state, "ADD", tokens[1], NULL);
    Product *product = make_product(tokens[1], tokens[2], tokens[3], price,
                                    (int)rating, (int)stock);
    put_product(state, product);
    snprintf(out, cap, "OK ADD %s", tokens[1]);
}

void apply_review(State *state, char **tokens, int count, char *out, size_t cap) {
    if (!require_arity(tokens, count, 3)) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    Product *product = get_product(state, tokens[1]);
    if (product == NULL) {
        snprintf(out, cap, "ERR NOTFOUND");
        return;
    }
    const char *error = NULL;
    int stars = 0;
    if (!parse_stars(tokens[2], &stars, &error)) {
        snprintf(out, cap, "%s", error);
        return;
    }
    record_action(state, "REVIEW", tokens[1], product);
    product->reviews += 1;
    product->review_sum += stars;
    snprintf(out, cap, "OK REVIEW %s %d %lld", tokens[1], product->reviews,
             review_avg_bp(product));
}

void apply_offer(State *state, char **tokens, int count, char *out, size_t cap) {
    if (!require_arity(tokens, count, 4)) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    Product *product = get_product(state, tokens[1]);
    if (product == NULL) {
        snprintf(out, cap, "ERR NOTFOUND");
        return;
    }
    const char *error = NULL;
    long long price = parse_bounded(tokens[3], 0, MAX_PRICE, &error);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    record_action(state, "OFFER", tokens[1], product);
    set_offer_price(product, tokens[2], price);
    long long best = best_price(product);
    snprintf(out, cap, "OK OFFER %s %s %lld %lld", tokens[1], tokens[2], best,
             worst_price(product) - best);
}

void apply_update(State *state, char **tokens, int count, char *out, size_t cap) {
    if (!require_arity(tokens, count, 4)) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    Product *product = get_product(state, tokens[1]);
    if (product == NULL) {
        snprintf(out, cap, "ERR NOTFOUND");
        return;
    }
    const char *field = tokens[2];
    const char *text = tokens[3];
    const char *error = NULL;
    long long numeric = 0;
    int numeric_field = 1;
    if (strcmp(field, "price") == 0) {
        numeric = parse_bounded(text, 0, MAX_PRICE, &error);
    } else if (strcmp(field, "rating") == 0) {
        numeric = parse_bounded(text, 0, MAX_RATING, &error);
    } else if (strcmp(field, "stock") == 0) {
        numeric = parse_bounded(text, 0, MAX_STOCK, &error);
    } else if (strcmp(field, "name") == 0 || strcmp(field, "category") == 0) {
        numeric_field = 0;
    } else {
        snprintf(out, cap, "ERR FIELD");
        return;
    }
    if (numeric_field && error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    record_action(state, "UPDATE", tokens[1], product);
    char rendered[64];
    snprintf(rendered, sizeof(rendered), "%s", text);
    if (strcmp(field, "name") == 0) {
        product->name = copy_text(text);
    } else if (strcmp(field, "category") == 0) {
        product->category = copy_text(text);
    } else if (strcmp(field, "price") == 0) {
        product->price = numeric;
        snprintf(rendered, sizeof(rendered), "%lld", numeric);
    } else if (strcmp(field, "rating") == 0) {
        product->rating = (int)numeric;
        snprintf(rendered, sizeof(rendered), "%lld", numeric);
    } else {
        product->stock = (int)numeric;
        snprintf(rendered, sizeof(rendered), "%lld", numeric);
    }
    snprintf(out, cap, "OK UPDATE %s %s %s", tokens[1], field, rendered);
}

void apply_delete(State *state, char **tokens, int count, char *out, size_t cap) {
    if (!require_arity(tokens, count, 2)) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    Product *product = get_product(state, tokens[1]);
    if (product == NULL) {
        snprintf(out, cap, "ERR NOTFOUND");
        return;
    }
    record_action(state, "DEL", tokens[1], product);
    drop_product(state, tokens[1]);
    snprintf(out, cap, "OK DEL %s", tokens[1]);
}
