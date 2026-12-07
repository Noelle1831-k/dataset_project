#include "common.hpp"

namespace engine {
namespace search {

namespace {
bool matches(const Dish &dish, i64 maxPrice, i64 minRating,
             const std::string &cuisine, const std::string &diet, int active) {
    if (dish.price > maxPrice || dish.rating < minRating || dish.active != active) {
        return false;
    }
    if (!cuisine.empty() && dish.cuisine != cuisine) {
        return false;
    }
    if (!diet.empty() && dish.diet != diet) {
        return false;
    }
    return true;
}

bool candidateBetter(const Dish &left, const Dish &right) {
    if (left.value() != right.value()) return left.value() > right.value();
    if (left.rating != right.rating) return left.rating > right.rating;
    if (left.price != right.price) return left.price < right.price;
    if (left.prep != right.prep) return left.prep < right.prep;
    return left.id < right.id;
}
}  // namespace

std::vector<Dish> filterDishes(const Registry &reg, i64 maxPrice, i64 minRating,
                               const std::string &cuisine, const std::string &diet,
                               int active, const std::string &sortName,
                               const std::string &order) {
    std::vector<Dish> rows;
    for (const Dish &dish : reg.orderedDishes()) {
        if (matches(dish, maxPrice, minRating, cuisine, diet, active)) {
            rows.push_back(dish);
        }
    }
    const bool descending = order == "desc";
    std::sort(rows.begin(), rows.end(), [&](const Dish &left, const Dish &right) {
        if (sortName == "id") {
            return descending ? left.id > right.id : left.id < right.id;
        }
        i64 leftKey = left.rating;
        i64 rightKey = right.rating;
        if (sortName == "price") {
            leftKey = left.price;
            rightKey = right.price;
        } else if (sortName == "prep") {
            leftKey = left.prep;
            rightKey = right.prep;
        } else if (sortName == "value") {
            leftKey = left.value();
            rightKey = right.value();
        }
        if (leftKey != rightKey) {
            return descending ? leftKey > rightKey : leftKey < rightKey;
        }
        return left.id < right.id;
    });
    return rows;
}

Selection selectPlan(const Registry &reg, i64 budget, i64 count,
                     const std::string &cuisine, const std::string &diet, i64 fee) {
    Selection result;
    i64 remaining = budget - fee;
    std::vector<Dish> candidates;
    for (const Dish &dish : reg.activeDishes()) {
        if ((!cuisine.empty() && dish.cuisine != cuisine) ||
            (!diet.empty() && dish.diet != diet)) {
            continue;
        }
        candidates.push_back(dish);
    }
    for (i64 picked = 0; picked < count; ++picked) {
        std::vector<Dish> affordable;
        for (const Dish &dish : candidates) {
            bool alreadyChosen = false;
            for (const Dish &used : result.chosen) {
                if (used.id == dish.id) {
                    alreadyChosen = true;
                    break;
                }
            }
            if (!alreadyChosen && dish.price <= remaining) {
                affordable.push_back(dish);
            }
        }
        if (affordable.empty()) {
            break;
        }
        std::sort(affordable.begin(), affordable.end(), candidateBetter);
        const Dish best = affordable.front();
        result.chosen.push_back(best);
        remaining -= best.price;
        result.spend += best.price;
        result.value += best.value();
    }
    return result;
}

}  // namespace search
}  // namespace engine
