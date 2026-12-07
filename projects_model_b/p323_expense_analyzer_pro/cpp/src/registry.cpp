#include "common.hpp"

using namespace std;

namespace engine {

bool reg_insert(Registry &reg, const Expense &rec) {
    if (reg.records.count(rec.rid) > 0 || reg.records.size() >= MAX_RECORDS) {
        return false;
    }
    reg.records[rec.rid] = rec;
    reg.order.push_back(rec.rid);
    reg.total_cents += rec.cents;
    return true;
}

bool reg_has(const Registry &reg, i64 rid) {
    return reg.records.count(rid) > 0;
}

bool reg_replace(Registry &reg, i64 rid, const Expense &rec) {
    auto it = reg.records.find(rid);
    if (it == reg.records.end()) {
        return false;
    }
    reg.total_cents += rec.cents - it->second.cents;
    it->second = rec;
    return true;
}

bool reg_remove(Registry &reg, i64 rid) {
    auto it = reg.records.find(rid);
    if (it == reg.records.end()) {
        return false;
    }
    reg.total_cents -= it->second.cents;
    reg.records.erase(it);
    for (size_t i = 0; i < reg.order.size(); i += 1) {
        if (reg.order[i] == rid) {
            reg.order.erase(reg.order.begin() + static_cast<long>(i));
            break;
        }
    }
    return true;
}

bool reg_set_budget(Registry &reg, const string &category, i64 cents) {
    if (reg.budgets.count(category) == 0 && reg.budgets.size() >= MAX_CATS) {
        return false;
    }
    reg.budgets[category] = cents;
    return true;
}

i64 reg_budget_of(const Registry &reg, const string &category) {
    auto it = reg.budgets.find(category);
    if (it == reg.budgets.end()) {
        return 0;
    }
    return it->second;
}

vector<string> reg_categories(const Registry &reg) {
    vector<string> names;
    for (const auto &pair : reg.budgets) {
        names.push_back(pair.first);
    }
    for (const auto &pair : reg.records) {
        bool found = false;
        for (const string &name : names) {
            if (name == pair.second.category) {
                found = true;
                break;
            }
        }
        if (!found) {
            names.push_back(pair.second.category);
        }
    }
    sort(names.begin(), names.end());
    return names;
}

unordered_map<string, i64> reg_spend_by_category(const Registry &reg) {
    unordered_map<string, i64> totals;
    for (const auto &pair : reg.records) {
        totals[pair.second.category] += pair.second.cents;
    }
    return totals;
}

vector<Expense> reg_live_records(const Registry &reg) {
    vector<Expense> rows;
    for (i64 rid : reg.order) {
        auto it = reg.records.find(rid);
        if (it != reg.records.end()) {
            rows.push_back(it->second);
        }
    }
    return rows;
}

Snapshot reg_snapshot(const Registry &reg) {
    Snapshot snap;
    snap.records = reg.records;
    snap.order = reg.order;
    snap.budgets = reg.budgets;
    return snap;
}

void reg_recalc(Registry &reg) {
    i64 total = 0;
    for (const auto &pair : reg.records) {
        total += pair.second.cents;
    }
    reg.total_cents = total;
}

void reg_restore(Registry &reg, const Snapshot &snap) {
    reg.records = snap.records;
    reg.order = snap.order;
    reg.budgets = snap.budgets;
    reg_recalc(reg);
}

}  // namespace engine
