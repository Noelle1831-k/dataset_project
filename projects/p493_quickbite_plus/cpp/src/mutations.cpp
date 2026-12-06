#include "app.hpp"

namespace {
const int DELIVERY_FEE = 250;
const int DELIVERY_FREE_LIMIT = 2000;

MutResult failure(const std::string &err) {
    MutResult result;
    result.ok = false;
    result.err = err;
    result.line = "";
    result.has_payload = false;
    return result;
}

MutResult success(const std::string &line) {
    MutResult result;
    result.ok = true;
    result.err = "";
    result.line = line;
    result.has_payload = false;
    return result;
}

MutResult success_with(const std::string &line, const Order &record) {
    MutResult result;
    result.ok = true;
    result.err = "";
    result.line = line;
    result.has_payload = true;
    result.payload = record;
    return result;
}
}

MutResult add_restaurant(Store &store, const std::vector<std::string> &tokens) {
    if (!valid_token(tokens[1]) || !valid_token(tokens[2]) || !valid_token(tokens[3])) {
        return failure("BAD_ID");
    }
    NumCheck rating = check_int(tokens[4], 0, 5000);
    if (!rating.ok) {
        return failure(rating.err);
    }
    NumCheck capacity = check_int(tokens[5], 1, 999);
    if (!capacity.ok) {
        return failure(capacity.err);
    }
    if (store.restaurant(tokens[1]) != nullptr) {
        return failure("DUP");
    }
    Restaurant house;
    house.rid = tokens[1];
    house.name = tokens[2];
    house.cuisine = tokens[3];
    house.rating_bp = rating.value;
    house.capacity = capacity.value;
    store.restaurants.push_back(house);
    return success("OK RESTAURANT " + tokens[1]);
}

MutResult add_dish(Store &store, const std::vector<std::string> &tokens) {
    if (!valid_token(tokens[1]) || !valid_token(tokens[2]) || !valid_token(tokens[3])) {
        return failure("BAD_ID");
    }
    NumCheck price = check_int(tokens[4], 1, 99999);
    if (!price.ok) {
        return failure(price.err);
    }
    NumCheck prep = check_int(tokens[5], 1, 600);
    if (!prep.ok) {
        return failure(prep.err);
    }
    NumCheck score = check_int(tokens[6], 0, 100);
    if (!score.ok) {
        return failure(score.err);
    }
    if (store.dish(tokens[1]) != nullptr) {
        return failure("DUP");
    }
    if (store.restaurant(tokens[2]) == nullptr) {
        return failure("NO_RESTAURANT");
    }
    Dish item;
    item.did = tokens[1];
    item.rid = tokens[2];
    item.name = tokens[3];
    item.price = price.value;
    item.score = score.value;
    item.prep = prep.value;
    store.dishes.push_back(item);
    return success("OK DISH " + tokens[1]);
}

MutResult add_user(Store &store, const std::vector<std::string> &tokens) {
    if (!valid_token(tokens[1]) || !valid_token(tokens[2]) || !valid_token(tokens[3])) {
        return failure("BAD_ID");
    }
    NumCheck budget = check_int(tokens[4], 0, 1000000);
    if (!budget.ok) {
        return failure(budget.err);
    }
    if (store.user(tokens[1]) != nullptr) {
        return failure("DUP");
    }
    User guest;
    guest.uid = tokens[1];
    guest.name = tokens[2];
    guest.cuisine = tokens[3];
    guest.budget = budget.value;
    store.users.push_back(guest);
    return success("OK USER " + tokens[1]);
}

MutResult place_order(Store &store, const std::vector<std::string> &tokens) {
    if (!valid_token(tokens[1]) || !valid_token(tokens[2]) || !valid_token(tokens[3])) {
        return failure("BAD_ID");
    }
    NumCheck qty = check_int(tokens[4], 1, 99);
    if (!qty.ok) {
        return failure(qty.err);
    }
    std::string mode;
    if (!check_mode(tokens[5], mode)) {
        return failure("BAD_NUM");
    }
    if (store.order(tokens[1]) != nullptr) {
        return failure("DUP");
    }
    User *guest = store.user(tokens[2]);
    if (guest == nullptr) {
        return failure("NO_USER");
    }
    Dish *item = store.dish(tokens[3]);
    if (item == nullptr) {
        return failure("NO_DISH");
    }
    Restaurant *house = store.restaurant(item->rid);
    if (house == nullptr) {
        return failure("NO_RESTAURANT");
    }
    if (store.active_at(house->rid) >= house->capacity) {
        return failure("CAPACITY");
    }
    int subtotal = item->price * qty.value;
    int fee = 0;
    if (mode == "DELIVERY") {
        fee = subtotal < DELIVERY_FREE_LIMIT ? DELIVERY_FEE : 0;
    }
    Order record;
    record.oid = tokens[1];
    record.uid = guest->uid;
    record.did = item->did;
    record.rid = house->rid;
    record.qty = qty.value;
    record.mode = mode;
    record.subtotal = subtotal;
    record.fee = fee;
    record.total = subtotal + fee;
    store.orders.push_back(record);
    store.orders_placed += 1;
    std::string line = "OK ORDER " + record.oid + " " + std::to_string(subtotal) + " " +
                       std::to_string(fee) + " " + std::to_string(record.total);
    return success_with(line, record);
}

MutResult cancel_order(Store &store, const std::vector<std::string> &tokens) {
    if (!valid_token(tokens[1])) {
        return failure("BAD_ID");
    }
    Order *record = store.order(tokens[1]);
    if (record == nullptr) {
        return failure("NO_ORDER");
    }
    Order saved = *record;
    store.drop_order(saved.oid);
    store.orders_cancelled += 1;
    return success_with("OK CANCEL " + saved.oid + " " + std::to_string(saved.total), saved);
}
