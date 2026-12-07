#include "common.hpp"
using namespace std;
using namespace engine;

Restaurant engine::make_restaurant(const string &rid, const string &name,
                                   i64 fee, i64 minimum, i64 eta) {
    Restaurant restaurant;
    restaurant.rid = rid;
    restaurant.name = name;
    restaurant.fee_cents = fee;
    restaurant.min_cents = minimum;
    restaurant.eta_min = eta;
    return restaurant;
}

Dish engine::make_dish(const string &did, const string &rid,
                       const string &name, i64 price, i64 prep) {
    Dish dish;
    dish.did = did;
    dish.rid = rid;
    dish.name = name;
    dish.price_cents = price;
    dish.prep_min = prep;
    return dish;
}

Menu engine::make_menu(const string &mid, const string &rid,
                       const vector<string> &dish_ids, const string &mode,
                       const Quote &quote) {
    Menu menu;
    menu.mid = mid;
    menu.rid = rid;
    menu.dish_ids = dish_ids;
    menu.mode = mode;
    menu.subtotal_cents = quote.subtotal;
    menu.fee_cents = quote.fee;
    menu.total_cents = quote.total;
    menu.eta_min = quote.eta;
    menu.status = "DRAFT";
    menu.slot = -1;
    return menu;
}

Menu engine::clone_menu(const Menu &menu) {
    Menu copy;
    copy.mid = menu.mid;
    copy.rid = menu.rid;
    copy.dish_ids = menu.dish_ids;
    copy.mode = menu.mode;
    copy.subtotal_cents = menu.subtotal_cents;
    copy.fee_cents = menu.fee_cents;
    copy.total_cents = menu.total_cents;
    copy.eta_min = menu.eta_min;
    copy.status = menu.status;
    copy.slot = menu.slot;
    return copy;
}

Quote engine::quote_build(const Restaurant &restaurant,
                          const vector<Dish> &dishes, const string &mode) {
    Quote quote;
    i64 max_prep = 0;
    for (const Dish &dish : dishes) {
        quote.subtotal += dish.price_cents;
        max_prep = max(max_prep, dish.prep_min);
    }
    quote.fee = mode == "pickup" ? 0 : restaurant.fee_cents;
    const i64 travel = mode == "delivery" ? 10 : 0;
    quote.eta = restaurant.eta_min + max_prep + travel;
    quote.total = quote.subtotal + quote.fee;
    return quote;
}

bool engine::transition_allowed(const string &current, const string &target) {
    if (target == "SCHEDULED") {
        return current == "DRAFT";
    }
    if (target == "CONFIRMED") {
        return current == "SCHEDULED";
    }
    if (target == "CANCELLED") {
        return current == "DRAFT" || current == "SCHEDULED"
            || current == "CONFIRMED";
    }
    return false;
}
