#include "common.hpp"
namespace engine {
using namespace std;
const char *status_text(Status status) { return status == Status::Active ? "active" : "cancelled"; }
string validate_id(const string &value) {
    if (value.empty() || value.size() > 16) throw EngineError("BAD_ID");
    for (char item : value) {
        if (!isalnum(static_cast<unsigned char>(item)) && item != '_' && item != '-') throw EngineError("BAD_ID");
    }
    return value;
}
vector<string> normalize_tags(const vector<string> &parts) {
    static const set<string> known = {"vegan", "glutenfree", "spicy", "dairy", "nutfree", "keto"};
    vector<string> tags;
    for (const string &part : parts) {
        string tag = lower_copy(part);
        if (known.count(tag) == 0) throw EngineError("BAD_TAG");
        tags.push_back(tag);
    }
    sort(tags.begin(), tags.end());
    tags.erase(unique(tags.begin(), tags.end()), tags.end());
    return tags;
}
Dish make_dish(const string &did, const string &rest, i64 price, i64 prep, const vector<string> &tag_parts) {
    if (price < 0 || price > 1000000 || prep < 0 || prep > 240) throw EngineError("BAD_RANGE");
    Dish dish{validate_id(did), validate_id(rest), price, prep, normalize_tags(tag_parts)};
    return dish;
}
void check_slot(const Dish &dish, const string &mode, i64 slot) {
    if (mode != "delivery" && mode != "pickup") throw EngineError("BAD_CHOICE");
    if (slot < 0 || slot > 1440) throw EngineError("BAD_RANGE");
    i64 lead = mode == "delivery" ? 15 : 10;
    if (slot < dish.prep + lead) throw EngineError("SLOT_WINDOW");
}
string check_note(const string &note) {
    if (note.empty() || note.size() > 24) throw EngineError("BAD_NOTE");
    for (char item : note) {
        if (!isalnum(static_cast<unsigned char>(item)) && item != '_' && item != '-') throw EngineError("BAD_NOTE");
    }
    return note;
}
Order make_order(const string &oid, const Dish &dish, i64 qty, const string &mode, i64 slot,
                 const string &note) {
    if (qty < 1 || qty > 9) throw EngineError("BAD_QTY");
    check_slot(dish, mode, slot);
    return Order{validate_id(oid), dish.did, qty, mode, slot, check_note(note), Status::Active};
}
Order modify_order(const Order &order, const Dish &dish, i64 qty, const string &mode, i64 slot,
                   const string &note) {
    if (order.status != Status::Active) throw EngineError("NOT_ACTIVE");
    return make_order(order.oid, dish, qty, mode, slot, note);
}
i64 total_of(const Order &order, const Dish &dish) {
    return dish.price * order.qty + (order.mode == "delivery" ? 299 : 0);
}
}
