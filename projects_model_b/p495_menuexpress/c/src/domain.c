#include "common.h"

void dom_make_restaurant(Restaurant *restaurant, const char *rid, const char *name,
                         int64_t fee, int64_t minimum, int64_t eta) {
    memset(restaurant, 0, sizeof(*restaurant));
    strcpy(restaurant->rid, rid);
    strcpy(restaurant->name, name);
    restaurant->fee_cents = fee;
    restaurant->min_cents = minimum;
    restaurant->eta_min = eta;
}

void dom_make_dish(Dish *dish, const char *did, const char *rid, const char *name,
                   int64_t price, int64_t prep) {
    memset(dish, 0, sizeof(*dish));
    strcpy(dish->did, did);
    strcpy(dish->rid, rid);
    strcpy(dish->name, name);
    dish->price_cents = price;
    dish->prep_min = prep;
}

void dom_make_menu(Menu *menu, const char *mid, const char *rid, const char *const *ids,
                   int id_count, const char *mode, const Quote *quote) {
    int index;
    memset(menu, 0, sizeof(*menu));
    strcpy(menu->mid, mid);
    strcpy(menu->rid, rid);
    menu->dish_count = id_count;
    for (index = 0; index < id_count; ++index) {
        strcpy(menu->dish_ids[index], ids[index]);
    }
    strcpy(menu->mode, mode);
    menu->subtotal_cents = quote->subtotal;
    menu->fee_cents = quote->fee;
    menu->total_cents = quote->total;
    menu->eta_min = quote->eta;
    strcpy(menu->status, "DRAFT");
    menu->slot = -1;
}

void dom_clone_menu(Menu *target, const Menu *source) {
    memcpy(target, source, sizeof(*target));
}

void dom_quote(const Restaurant *restaurant, const Dish *dishes, int count,
               const char *mode, Quote *quote) {
    int index;
    int64_t max_prep = 0;
    quote->subtotal = 0;
    for (index = 0; index < count; ++index) {
        quote->subtotal += dishes[index].price_cents;
        if (dishes[index].prep_min > max_prep) {
            max_prep = dishes[index].prep_min;
        }
    }
    quote->fee = strcmp(mode, "pickup") == 0 ? 0 : restaurant->fee_cents;
    quote->eta = restaurant->eta_min + max_prep
        + (strcmp(mode, "delivery") == 0 ? 10 : 0);
    quote->total = quote->subtotal + quote->fee;
}

int dom_transition_allowed(const char *current, const char *target) {
    if (strcmp(target, "SCHEDULED") == 0) {
        return strcmp(current, "DRAFT") == 0;
    }
    if (strcmp(target, "CONFIRMED") == 0) {
        return strcmp(current, "SCHEDULED") == 0;
    }
    if (strcmp(target, "CANCELLED") == 0) {
        return strcmp(current, "DRAFT") == 0
            || strcmp(current, "SCHEDULED") == 0
            || strcmp(current, "CONFIRMED") == 0;
    }
    return 0;
}
