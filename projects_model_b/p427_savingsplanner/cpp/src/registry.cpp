#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool same_kind(const string &left, const string &right) {
    return left == right;
}

}  // namespace

Goal &Registry::find_goal(const string &goal_id) {
    auto it = goals.find(goal_id);
    if (it == goals.end()) {
        throw ProtocolError(Code::NotFound);
    }
    return it->second;
}

bool Registry::has_goal(const string &goal_id) const {
    return goals.find(goal_id) != goals.end();
}

bool Registry::has_txn(const string &txn_id) const {
    return txns.find(txn_id) != txns.end();
}

void Registry::check_goal_slot() const {
    if (goals.size() >= MAX_GOALS) {
        throw ProtocolError(Code::Range);
    }
}

void Registry::check_txn_slot() const {
    if (txns.size() >= MAX_TXNS) {
        throw ProtocolError(Code::Range);
    }
}

void Registry::check_category_slot(const string &category) const {
    if (categories.find(category) == categories.end() &&
        categories.size() >= MAX_CATEGORIES) {
        throw ProtocolError(Code::Range);
    }
}

Goal &Registry::add_goal(const string &goal_id, i64 target_cents, i64 due_day) {
    Goal goal = build_goal(goal_id, target_cents, due_day, next_seq);
    next_seq += 1;
    Goal &stored = goals.emplace(goal_id, goal).first->second;
    order.push_back(goal_id);
    return stored;
}

void Registry::add_txn(const string &txn_id, i64 amount, const string &category,
                       const string &kind) {
    Txn txn;
    txn.kind = kind;
    txn.amount = amount;
    txn.category = category;
    txns[txn_id] = txn;
    CategorySlot &slot = categories[category];
    if (same_kind(kind, "INCOME")) {
        income_cents += amount;
        slot.income += amount;
    } else {
        expense_cents += amount;
        slot.expense += amount;
    }
}

i64 Registry::net_cents() const {
    return income_cents - expense_cents;
}

size_t Registry::goal_count() const {
    return goals.size();
}

vector<Goal> Registry::goal_list() const {
    vector<Goal> list;
    for (const string &goal_id : order) {
        auto it = goals.find(goal_id);
        if (it != goals.end()) {
            list.push_back(it->second);
        }
    }
    return list;
}

size_t Registry::complete_count() const {
    size_t count = 0;
    for (const auto &entry : goals) {
        if (entry.second.progress_bp() >= BP_SCALE) {
            count += 1;
        }
    }
    return count;
}

pair<string, i64> Registry::top_expense_category() const {
    string best_name = "none";
    i64 best_amount = 0;
    for (const auto &entry : categories) {
        i64 amount = entry.second.expense;
        if (amount > best_amount ||
            (amount == best_amount && amount > 0 && entry.first < best_name)) {
            best_name = entry.first;
            best_amount = amount;
        }
    }
    if (best_amount == 0) {
        return make_pair(string("none"), static_cast<i64>(0));
    }
    return make_pair(best_name, best_amount);
}

Registry Registry::snapshot() const {
    return *this;
}

void Registry::restore(const Registry &snapshot) {
    goals = snapshot.goals;
    order = snapshot.order;
    txns = snapshot.txns;
    categories = snapshot.categories;
    income_cents = snapshot.income_cents;
    expense_cents = snapshot.expense_cents;
    next_seq = snapshot.next_seq;
}

Summary engine::summarize(const vector<Goal> &goals) {
    Summary result;
    for (const Goal &goal : goals) {
        result.sum_target += goal.target_cents;
        result.sum_funded += goal.funded_cents;
        result.sum_gap += gap_of(goal.funded_cents, goal.target_cents);
        result.values.push_back(goal.progress_bp());
    }
    return result;
}
