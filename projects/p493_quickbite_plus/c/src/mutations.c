#include "app.h"

#define DELIVERY_FEE 250
#define DELIVERY_FREE_LIMIT 2000

static MutResult failure(const char *err) {
    MutResult result;
    memset(&result, 0, sizeof(result));
    result.ok = 0;
    result.err = err;
    return result;
}

static MutResult success(const char *line) {
    MutResult result;
    memset(&result, 0, sizeof(result));
    result.ok = 1;
    result.err = NULL;
    snprintf(result.line, sizeof(result.line), "%s", line);
    return result;
}

static MutResult success_with(const char *line, const Order *record) {
    MutResult result;
    memset(&result, 0, sizeof(result));
    result.ok = 1;
    result.err = NULL;
    snprintf(result.line, sizeof(result.line), "%s", line);
    result.has_payload = 1;
    result.payload = *record;
    return result;
}

MutResult add_restaurant(Store *store, char **tokens) {
    if (!valid_token(tokens[1]) || !valid_token(tokens[2]) || !valid_token(tokens[3])) {
        return failure("BAD_ID");
    }
    int rating = 0;
    const char *err = check_int(tokens[4], 0, 5000, &rating);
    if (err != NULL) {
        return failure(err);
    }
    int capacity = 0;
    err = check_int(tokens[5], 1, 999, &capacity);
    if (err != NULL) {
        return failure(err);
    }
    if (store_restaurant(store, tokens[1]) != NULL) {
        return failure("DUP");
    }
    if (store->restaurant_count >= MAX_ITEMS) {
        return failure("CAPACITY");
    }
    Restaurant *house = &store->restaurants[store->restaurant_count];
    memset(house, 0, sizeof(*house));
    snprintf(house->rid, sizeof(house->rid), "%s", tokens[1]);
    snprintf(house->name, sizeof(house->name), "%s", tokens[2]);
    snprintf(house->cuisine, sizeof(house->cuisine), "%s", tokens[3]);
    house->rating_bp = rating;
    house->capacity = capacity;
    store->restaurant_count += 1;
    char line[MAX_LINE];
    snprintf(line, sizeof(line), "OK RESTAURANT %s", tokens[1]);
    return success(line);
}

MutResult add_dish(Store *store, char **tokens) {
    if (!valid_token(tokens[1]) || !valid_token(tokens[2]) || !valid_token(tokens[3])) {
        return failure("BAD_ID");
    }
    int price = 0;
    const char *err = check_int(tokens[4], 1, 99999, &price);
    if (err != NULL) {
        return failure(err);
    }
    int prep = 0;
    err = check_int(tokens[5], 1, 600, &prep);
    if (err != NULL) {
        return failure(err);
    }
    int score = 0;
    err = check_int(tokens[6], 0, 100, &score);
    if (err != NULL) {
        return failure(err);
    }
    if (store_dish(store, tokens[1]) != NULL) {
        return failure("DUP");
    }
    if (store_restaurant(store, tokens[2]) == NULL) {
        return failure("NO_RESTAURANT");
    }
    if (store->dish_count >= MAX_ITEMS) {
        return failure("CAPACITY");
    }
    Dish *item = &store->dishes[store->dish_count];
    memset(item, 0, sizeof(*item));
    snprintf(item->did, sizeof(item->did), "%s", tokens[1]);
    snprintf(item->rid, sizeof(item->rid), "%s", tokens[2]);
    snprintf(item->name, sizeof(item->name), "%s", tokens[3]);
    item->price = price;
    item->score = score;
    item->prep = prep;
    store->dish_count += 1;
    char line[MAX_LINE];
    snprintf(line, sizeof(line), "OK DISH %s", tokens[1]);
    return success(line);
}

MutResult add_user(Store *store, char **tokens) {
    if (!valid_token(tokens[1]) || !valid_token(tokens[2]) || !valid_token(tokens[3])) {
        return failure("BAD_ID");
    }
    int budget = 0;
    const char *err = check_int(tokens[4], 0, 1000000, &budget);
    if (err != NULL) {
        return failure(err);
    }
    if (store_user(store, tokens[1]) != NULL) {
        return failure("DUP");
    }
    if (store->user_count >= MAX_ITEMS) {
        return failure("CAPACITY");
    }
    User *guest = &store->users[store->user_count];
    memset(guest, 0, sizeof(*guest));
    snprintf(guest->uid, sizeof(guest->uid), "%s", tokens[1]);
    snprintf(guest->name, sizeof(guest->name), "%s", tokens[2]);
    snprintf(guest->cuisine, sizeof(guest->cuisine), "%s", tokens[3]);
    guest->budget = budget;
    store->user_count += 1;
    char line[MAX_LINE];
    snprintf(line, sizeof(line), "OK USER %s", tokens[1]);
    return success(line);
}

MutResult place_order(Store *store, char **tokens) {
    if (!valid_token(tokens[1]) || !valid_token(tokens[2]) || !valid_token(tokens[3])) {
        return failure("BAD_ID");
    }
    int qty = 0;
    const char *err = check_int(tokens[4], 1, 99, &qty);
    if (err != NULL) {
        return failure(err);
    }
    char mode[16];
    memset(mode, 0, sizeof(mode));
    if (!check_mode(tokens[5], mode, sizeof(mode))) {
        return failure("BAD_NUM");
    }
    if (store_order(store, tokens[1]) != NULL) {
        return failure("DUP");
    }
    User *guest = store_user(store, tokens[2]);
    if (guest == NULL) {
        return failure("NO_USER");
    }
    Dish *item = store_dish(store, tokens[3]);
    if (item == NULL) {
        return failure("NO_DISH");
    }
    Restaurant *house = store_restaurant(store, item->rid);
    if (house == NULL) {
        return failure("NO_RESTAURANT");
    }
    if (store_active_at(store, house->rid) >= house->capacity) {
        return failure("CAPACITY");
    }
    if (store->order_count >= MAX_ITEMS) {
        return failure("CAPACITY");
    }
    int subtotal = item->price * qty;
    int fee = 0;
    if (strcmp(mode, "DELIVERY") == 0) {
        fee = subtotal < DELIVERY_FREE_LIMIT ? DELIVERY_FEE : 0;
    }
    Order *record = &store->orders[store->order_count];
    memset(record, 0, sizeof(*record));
    snprintf(record->oid, sizeof(record->oid), "%s", tokens[1]);
    snprintf(record->uid, sizeof(record->uid), "%s", guest->uid);
    snprintf(record->did, sizeof(record->did), "%s", item->did);
    snprintf(record->rid, sizeof(record->rid), "%s", house->rid);
    snprintf(record->mode, sizeof(record->mode), "%s", mode);
    record->qty = qty;
    record->subtotal = subtotal;
    record->fee = fee;
    record->total = subtotal + fee;
    store->order_count += 1;
    store->orders_placed += 1;
    char line[MAX_LINE];
    snprintf(line, sizeof(line), "OK ORDER %s %d %d %d", record->oid, subtotal, fee, record->total);
    return success_with(line, record);
}

MutResult cancel_order(Store *store, char **tokens) {
    if (!valid_token(tokens[1])) {
        return failure("BAD_ID");
    }
    Order *record = store_order(store, tokens[1]);
    if (record == NULL) {
        return failure("NO_ORDER");
    }
    Order saved = *record;
    store_drop_order(store, saved.oid);
    store->orders_cancelled += 1;
    char line[MAX_LINE];
    snprintf(line, sizeof(line), "OK CANCEL %s %d", saved.oid, saved.total);
    return success_with(line, &saved);
}
