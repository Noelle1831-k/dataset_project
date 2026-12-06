#include "app.h"

State *create_state(void) {
    State *state = (State *)malloc(sizeof(State));
    if (state == NULL) {
        return NULL;
    }
    state->items = NULL;
    state->count = 0;
    state->capacity = 0;
    state->history = NULL;
    state->history_count = 0;
    state->history_capacity = 0;
    return state;
}

Product *make_product(const char *id, const char *name, const char *category,
                      long long price, int rating, int stock) {
    Product *product = (Product *)malloc(sizeof(Product));
    if (product == NULL) {
        return NULL;
    }
    product->id = copy_text(id);
    product->name = copy_text(name);
    product->category = copy_text(category);
    product->price = price;
    product->rating = rating;
    product->stock = stock;
    product->reviews = 0;
    product->review_sum = 0;
    product->offers = NULL;
    product->offer_count = 0;
    product->offer_capacity = 0;
    return product;
}

int has_product(State *state, const char *id) {
    return get_product(state, id) != NULL;
}

Product *get_product(State *state, const char *id) {
    int index = 0;
    while (index < state->count) {
        if (strcmp(state->items[index]->id, id) == 0) {
            return state->items[index];
        }
        index += 1;
    }
    return NULL;
}

static void grow_items(State *state) {
    if (state->count < state->capacity) {
        return;
    }
    int next = state->capacity == 0 ? 8 : state->capacity * 2;
    Product **grown = (Product **)realloc(state->items, sizeof(Product *) * (size_t)next);
    if (grown == NULL) {
        return;
    }
    state->items = grown;
    state->capacity = next;
}

void put_product(State *state, Product *product) {
    int index = 0;
    while (index < state->count) {
        if (strcmp(state->items[index]->id, product->id) == 0) {
            state->items[index] = product;
            return;
        }
        index += 1;
    }
    grow_items(state);
    if (state->count >= state->capacity) {
        return;
    }
    state->items[state->count] = product;
    state->count += 1;
}

int drop_product(State *state, const char *id) {
    int index = 0;
    while (index < state->count) {
        if (strcmp(state->items[index]->id, id) == 0) {
            int shift = index;
            while (shift + 1 < state->count) {
                state->items[shift] = state->items[shift + 1];
                shift += 1;
            }
            state->count -= 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}

void set_offer_price(Product *product, const char *retailer, long long price) {
    int index = 0;
    while (index < product->offer_count) {
        if (strcmp(product->offers[index].retailer, retailer) == 0) {
            product->offers[index].price = price;
            return;
        }
        index += 1;
    }
    if (product->offer_count >= product->offer_capacity) {
        int next = product->offer_capacity == 0 ? 4 : product->offer_capacity * 2;
        Offer *grown = (Offer *)realloc(product->offers, sizeof(Offer) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        product->offers = grown;
        product->offer_capacity = next;
    }
    product->offers[product->offer_count].retailer = copy_text(retailer);
    product->offers[product->offer_count].price = price;
    product->offer_count += 1;
}

Product *clone_product(const Product *source) {
    Product *copy = make_product(source->id, source->name, source->category,
                                 source->price, source->rating, source->stock);
    if (copy == NULL) {
        return NULL;
    }
    copy->reviews = source->reviews;
    copy->review_sum = source->review_sum;
    int index = 0;
    while (index < source->offer_count) {
        set_offer_price(copy, source->offers[index].retailer, source->offers[index].price);
        index += 1;
    }
    return copy;
}

long long best_price(const Product *product) {
    long long best = product->price;
    int index = 0;
    while (index < product->offer_count) {
        if (product->offers[index].price < best) {
            best = product->offers[index].price;
        }
        index += 1;
    }
    return best;
}

long long worst_price(const Product *product) {
    long long worst = product->price;
    int index = 0;
    while (index < product->offer_count) {
        if (product->offers[index].price > worst) {
            worst = product->offers[index].price;
        }
        index += 1;
    }
    return worst;
}

int offer_count(const Product *product) {
    return product->offer_count;
}

long long review_avg_bp(const Product *product) {
    if (product->reviews <= 0) {
        return 0;
    }
    return ((long long)product->review_sum * 10000LL) / ((long long)product->reviews * 5LL);
}

long long effective_rating(const Product *product) {
    if (product->reviews <= 0) {
        return (long long)product->rating;
    }
    return ((long long)product->rating + review_avg_bp(product)) / 2LL;
}
