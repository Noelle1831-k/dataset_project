#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::utilBp(i64 spent, i64 budget) {
    if (budget <= 0) {
        return spent == 0 ? 0 : 10000;
    }
    return (spent * 10000) / budget;
}

const char *engine::statusOf(i64 spent, i64 budget) {
    if (spent > budget) {
        return "over";
    }
    if (spent == budget) {
        return "exact";
    }
    return "under";
}

i64 engine::overspendOf(i64 spent, i64 budget) {
    i64 gap = spent - budget;
    return gap > 0 ? gap : 0;
}

i64 engine::remainingOf(i64 spent, i64 budget) {
    i64 gap = budget - spent;
    return gap > 0 ? gap : 0;
}

Snapshot engine::snapshotOf(const Category &category) {
    Snapshot snapshot;
    snapshot.name = category.name;
    snapshot.budget = category.budget;
    snapshot.spent = category.spent;
    snapshot.count = category.count;
    return snapshot;
}

Category engine::restoreCategory(const Snapshot &snapshot) {
    Category category;
    category.name = snapshot.name;
    category.budget = snapshot.budget;
    category.spent = snapshot.spent;
    category.count = snapshot.count;
    return category;
}

i64 Category::util() const {
    return utilBp(spent, budget);
}

const char *Category::status() const {
    return statusOf(spent, budget);
}

i64 Category::overspend() const {
    return overspendOf(spent, budget);
}

i64 Category::remaining() const {
    return remainingOf(spent, budget);
}
