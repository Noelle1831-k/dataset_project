#include "common.hpp"

namespace engine {

string status_code(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::Arg: return "ARG";
        case Status::Plan: return "PLAN";
        case Status::Range: return "RANGE";
        case Status::Exists: return "EXISTS";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Limit: return "LIMIT";
        case Status::Budget: return "BUDGET";
        default: return "OK";
    }
}

i64 plan_capacity(const string& plan) {
    if (plan == "BASIC") return 2;
    if (plan == "PLUS") return 4;
    return 6;
}

i64 plan_budget(const string& plan) {
    if (plan == "BASIC") return 6000;
    if (plan == "PLUS") return 12000;
    return 18000;
}

i64 delivery_fee(const string& plan) {
    if (plan == "BASIC") return 499;
    if (plan == "PLUS") return 299;
    return 0;
}

Item new_item(const string& id, const string& restaurant, i64 price, i64 prep, i64 slots) {
    Item item;
    item.item_id = id;
    item.restaurant = restaurant;
    item.price = price;
    item.prep = prep;
    item.slots = slots;
    return item;
}

Subscriber new_subscriber(const string& uid, const string& plan, i64 zipcode) {
    Subscriber user;
    user.uid = uid;
    user.plan = plan;
    user.zipcode = zipcode;
    return user;
}

Totals basket_totals(const map<string, i64>& selections, const map<string, Item>& menu) {
    Totals totals;
    for (const auto& entry : selections) {
        auto found = menu.find(entry.first);
        if (found != menu.end()) {
            totals.meals += entry.second;
            totals.subtotal += found->second.price * entry.second;
        }
    }
    return totals;
}

}  // namespace engine
