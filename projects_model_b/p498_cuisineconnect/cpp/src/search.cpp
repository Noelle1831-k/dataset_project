#include "common.hpp"
namespace engine {
using namespace std;
struct Query {
    string id, rest, tag, sort;
    optional<i64> maxprice, minprep;
    i64 top;
    bool desc;
};
static bool present(const Args &args, const string &key) { return args.count(key) != 0; }
static string value_of(const Args &args, const string &key) { return args.count(key) == 0 ? "" : args.at(key); }
static Query prepare(const Args &args, bool dish_mode) {
    set<string> allowed = {"type", "id", "rest", "tag", "maxprice", "minprep", "sort", "order", "top"};
    if (!dish_mode) { allowed.insert("status"); allowed.insert("mode"); }
    reject_unknown(args, allowed);
    Query query{value_of(args, "id"), value_of(args, "rest"), lower_copy(value_of(args, "tag")), "",
                nullopt, nullopt, 0, false};
    if (present(args, "maxprice")) query.maxprice = parse_int_arg(args, "maxprice", 0, 1000000);
    if (present(args, "minprep")) query.minprep = parse_int_arg(args, "minprep", 0, 240);
    query.top = parse_int_arg(args, "top", 1, 50, false, 50);
    query.desc = parse_choice(args, "order", {"asc", "desc"}, string("asc")) == "desc";
    if (!query.tag.empty() && query.tag != "vegan" && query.tag != "glutenfree" && query.tag != "spicy" &&
        query.tag != "dairy" && query.tag != "nutfree" && query.tag != "keto") throw EngineError("BAD_TAG");
    query.sort = dish_mode
        ? parse_choice(args, "sort", {"price", "prep", "id", "rest"}, string("id"))
        : parse_choice(args, "sort", {"total", "slot", "qty", "id", "rest"}, string("id"));
    return query;
}
static bool has_tag(const Dish &dish, const string &tag) {
    return tag.empty() || find(dish.tags.begin(), dish.tags.end(), tag) != dish.tags.end();
}
vector<Dish> filter_dishes(const Registry &registry, const Args &args) {
    Query query = prepare(args, true);
    vector<Dish> items;
    for (const Dish &dish : registry.dish_list()) {
        if (!query.id.empty() && dish.did != query.id) continue;
        if (!query.rest.empty() && dish.rest != query.rest) continue;
        if (!has_tag(dish, query.tag)) continue;
        if (query.maxprice && dish.price > *query.maxprice) continue;
        if (query.minprep && dish.prep < *query.minprep) continue;
        items.push_back(dish);
    }
    stable_sort(items.begin(), items.end(), [](const Dish &left, const Dish &right) { return left.did < right.did; });
    auto primary = [&query](const Dish &left, const Dish &right) {
        if (query.sort == "price") return left.price < right.price;
        if (query.sort == "prep") return left.prep < right.prep;
        if (query.sort == "rest") return left.rest < right.rest;
        return left.did < right.did;
    };
    stable_sort(items.begin(), items.end(), [&](const Dish &left, const Dish &right) {
        return query.desc ? primary(right, left) : primary(left, right);
    });
    if (static_cast<i64>(items.size()) > query.top) items.resize(static_cast<size_t>(query.top));
    return items;
}
vector<OrderHit> filter_orders(const Registry &registry, const Args &args) {
    Query query = prepare(args, false);
    string status = value_of(args, "status");
    string mode = value_of(args, "mode");
    if (!status.empty() && status != "active" && status != "cancelled") throw EngineError("BAD_CHOICE");
    if (!mode.empty() && mode != "delivery" && mode != "pickup") throw EngineError("BAD_CHOICE");
    vector<OrderHit> pairs;
    for (const Order &order : registry.order_list()) {
        const Dish &dish = registry.dishes.at(order.did);
        if (!query.id.empty() && order.oid != query.id) continue;
        if (!query.rest.empty() && dish.rest != query.rest) continue;
        if (!has_tag(dish, query.tag)) continue;
        if (query.maxprice && dish.price > *query.maxprice) continue;
        if (query.minprep && dish.prep < *query.minprep) continue;
        if (!status.empty() && status_text(order.status) != status) continue;
        if (!mode.empty() && order.mode != mode) continue;
        pairs.push_back(OrderHit{order, total_of(order, dish)});
    }
    stable_sort(pairs.begin(), pairs.end(), [](const OrderHit &left, const OrderHit &right) {
        return left.order.oid < right.order.oid;
    });
    auto primary = [&](const OrderHit &left, const OrderHit &right) {
        if (query.sort == "total") return left.total < right.total;
        if (query.sort == "slot") return left.order.slot < right.order.slot;
        if (query.sort == "qty") return left.order.qty < right.order.qty;
        if (query.sort == "rest") return registry.dishes.at(left.order.did).rest < registry.dishes.at(right.order.did).rest;
        return left.order.oid < right.order.oid;
    };
    stable_sort(pairs.begin(), pairs.end(), [&](const OrderHit &left, const OrderHit &right) {
        return query.desc ? primary(right, left) : primary(left, right);
    });
    if (static_cast<i64>(pairs.size()) > query.top) pairs.resize(static_cast<size_t>(query.top));
    return pairs;
}
}
