#include "common.hpp"

namespace engine {

OperationEngine::OperationEngine(Registry& registry_ref, JournalLog& journal_ref)
    : registry(registry_ref), journal(journal_ref) {}

vector<string> OperationEngine::register_user(const string& uid, const string& plan, i64 zipcode) {
    registry.add_user(new_subscriber(uid, plan, zipcode));
    return {render_register(registry.get_user(uid))};
}

vector<string> OperationEngine::catalog(const string& item_id, const string& restaurant, i64 price, i64 prep, i64 slots) {
    registry.add_item(new_item(item_id, restaurant, price, prep, slots));
    return {render_item(registry.get_item(item_id))};
}

vector<string> OperationEngine::select(const string& uid, const string& item_id, i64 qty) {
    Subscriber& user = registry.get_user(uid);
    registry.get_item(item_id);
    map<string, i64> proposed = user.selections;
    proposed[item_id] = qty;
    Totals totals = basket_totals(proposed, registry.menu);
    i64 capacity = plan_capacity(user.plan);
    i64 budget = plan_budget(user.plan);
    if (totals.meals > capacity) {
        throw DomainError{Status::Limit};
    }
    if (totals.subtotal > budget) {
        throw DomainError{Status::Budget};
    }
    journal.capture(user);
    user.selections = proposed;
    user.version += 1;
    return {render_basket("SELECT", user, item_id, qty, totals.meals, totals.subtotal)};
}

vector<string> OperationEngine::cancel(const string& uid, const string& item_id) {
    Subscriber& user = registry.get_user(uid);
    auto selected = user.selections.find(item_id);
    if (selected == user.selections.end()) {
        throw DomainError{Status::Empty};
    }
    map<string, i64> proposed = user.selections;
    proposed.erase(item_id);
    Totals totals = basket_totals(proposed, registry.menu);
    journal.capture(user);
    user.selections = proposed;
    user.version += 1;
    return {render_basket("CANCEL", user, item_id, 0, totals.meals, totals.subtotal)};
}

vector<string> OperationEngine::schedule(const string& uid, i64 day, i64 window) {
    Subscriber& user = registry.get_user(uid);
    Totals totals = registry.basket(user);
    i64 fee = delivery_fee(user.plan);
    journal.capture(user);
    user.day = day;
    user.window = window;
    user.version += 1;
    return {render_schedule(user, fee, totals.subtotal)};
}

vector<string> OperationEngine::rollback(const string& uid) {
    Subscriber& user = registry.get_user(uid);
    journal.restore(user);
    Totals totals = registry.basket(user);
    return {render_rollback(user, totals.meals, totals.subtotal)};
}

}  // namespace engine
