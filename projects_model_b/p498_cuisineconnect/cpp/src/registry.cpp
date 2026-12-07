#include "common.hpp"
namespace engine {
using namespace std;
void Registry::add_dish(const Dish &dish) {
    if (dishes.count(dish.did) != 0) throw EngineError("DUP_ID");
    dishes.emplace(dish.did, dish);
}
void Registry::add_order(const Order &order) {
    if (orders.count(order.oid) != 0) throw EngineError("DUP_ID");
    if (dishes.count(order.did) == 0) throw EngineError("NOT_FOUND");
    orders.emplace(order.oid, order);
}
Dish Registry::get_dish(const string &did) const {
    auto found = dishes.find(did);
    if (found == dishes.end()) throw EngineError("NOT_FOUND");
    return found->second;
}
Order Registry::get_order(const string &oid) const {
    auto found = orders.find(oid);
    if (found == orders.end()) throw EngineError("NOT_FOUND");
    return found->second;
}
void Registry::put_order(const Order &order) {
    if (orders.count(order.oid) == 0) throw EngineError("NOT_FOUND");
    orders[order.oid] = order;
}
vector<Dish> Registry::dish_list() const {
    vector<Dish> result;
    for (const auto &entry : dishes) result.push_back(entry.second);
    sort(result.begin(), result.end(), [](const Dish &left, const Dish &right) { return left.did < right.did; });
    return result;
}
vector<Order> Registry::order_list() const {
    vector<Order> result;
    for (const auto &entry : orders) result.push_back(entry.second);
    sort(result.begin(), result.end(), [](const Order &left, const Order &right) { return left.oid < right.oid; });
    return result;
}
vector<Order> Registry::active_orders() const {
    vector<Order> result;
    for (const Order &order : order_list()) if (order.status == Status::Active) result.push_back(order);
    return result;
}
Counts Registry::counts() const {
    i64 active = 0;
    for (const auto &entry : orders) if (entry.second.status == Status::Active) ++active;
    return Counts{static_cast<i64>(dishes.size()), static_cast<i64>(orders.size()), active,
                  static_cast<i64>(orders.size()) - active};
}
RegistryState Registry::snapshot() const { return RegistryState{dishes, orders}; }
void Registry::restore(const RegistryState &state) {
    dishes = state.dishes;
    orders = state.orders;
}
}
