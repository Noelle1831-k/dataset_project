#include "common.h"

static const char *const DOM_DISH_FIELDS[] = {
    "id", "restaurant", "price", "rating", "prep", "cuisine", "diet"
};

static const Pair *find_pair(const Pair *pairs, int count, const char *key) {
    for (int index = 0; index < count; ++index) {
        if (strcmp(pairs[index].key, key) == 0) {
            return &pairs[index];
        }
    }
    return NULL;
}

int64_t dom_value(const Dish *dish) {
    return (dish->rating * 100000) / (dish->price + 250 * dish->prep + 1);
}

int dom_build_dish(const Pair *pairs, int count, Dish *out) {
    if (pairs == NULL || out == NULL || count < 7) {
        return 0;
    }
    if (lex_require_keys(pairs, count, DOM_DISH_FIELDS, 7) == 0) {
        return 0;
    }
    Dish dish;
    memset(&dish, 0, sizeof(dish));
    if (!lex_decode_token(find_pair(pairs, count, "id")->value, 1, 16,
                          dish.id, sizeof(dish.id)) ||
        !lex_decode_token(find_pair(pairs, count, "restaurant")->value, 1, 20,
                          dish.restaurant, sizeof(dish.restaurant)) ||
        !lex_decode_token(find_pair(pairs, count, "cuisine")->value, 1, 20,
                          dish.cuisine, sizeof(dish.cuisine)) ||
        !lex_decode_token(find_pair(pairs, count, "diet")->value, 1, 20,
                          dish.diet, sizeof(dish.diet))) {
        return 0;
    }
    if (!lex_decode_int(find_pair(pairs, count, "price")->value, 0, 200000, &dish.price) ||
        !lex_decode_int(find_pair(pairs, count, "rating")->value, 0, 10000, &dish.rating) ||
        !lex_decode_int(find_pair(pairs, count, "prep")->value, 1, 180, &dish.prep)) {
        return 0;
    }
    dish.active = 1;
    *out = dish;
    return 1;
}

int dom_is_premium(const Dish *dish) {
    return dish->active == 1 && dish->rating >= 9000 && dish->price <= 1500;
}
