#include "common.hpp"

namespace engine {
namespace metrics {

namespace {
i64 meanPrice(const std::vector<Dish> &dishes) {
    if (dishes.empty()) return 0;
    i64 total = 0;
    for (const Dish &dish : dishes) total += dish.price;
    return total / static_cast<i64>(dishes.size());
}

i64 medianPrice(const std::vector<Dish> &dishes) {
    if (dishes.empty()) return 0;
    std::vector<i64> values;
    for (const Dish &dish : dishes) values.push_back(dish.price);
    std::sort(values.begin(), values.end());
    return values[(values.size() - 1) / 2];
}

i64 p90Rating(const std::vector<Dish> &dishes) {
    if (dishes.empty()) return 0;
    std::vector<i64> values;
    for (const Dish &dish : dishes) values.push_back(dish.rating);
    std::sort(values.begin(), values.end());
    const std::size_t index = static_cast<std::size_t>((9 * static_cast<i64>(values.size()) + 9) / 10) - 1;
    return values[index];
}

std::string topCuisine(const std::vector<Dish> &dishes) {
    std::map<std::string, i64> counts;
    for (const Dish &dish : dishes) ++counts[dish.cuisine];
    if (counts.empty()) return "-";
    std::string best = "-";
    i64 bestCount = -1;
    for (const auto &entry : counts) {
        if (entry.second > bestCount) {
            best = entry.first;
            bestCount = entry.second;
        }
    }
    return best;
}

std::string topValueDish(const std::vector<Dish> &dishes) {
    if (dishes.empty()) return "-";
    const Dish *best = nullptr;
    for (const Dish &dish : dishes) {
        if (best == nullptr || dish.value() > best->value() ||
            (dish.value() == best->value() && dish.id < best->id)) {
            best = &dish;
        }
    }
    return best->id;
}
}  // namespace

std::vector<std::string> reportLines(const Registry &reg, const Journal &log) {
    const std::vector<Dish> dishes = reg.orderedDishes();
    i64 active = 0;
    i64 premium = 0;
    for (const Dish &dish : dishes) {
        if (dish.active == 1) ++active;
        if (domain::isPremium(dish)) ++premium;
    }
    std::ostringstream out;
    out << "REPORT dishes=" << dishes.size() << " active=" << active
        << " plans=" << reg.planCount() << " premium=" << premium
        << " avg_price=" << meanPrice(dishes) << " median_price=" << medianPrice(dishes)
        << " p90_rating=" << p90Rating(dishes) << " top_cuisine=" << topCuisine(dishes)
        << " top_value=" << topValueDish(dishes) << " mutations=" << reg.mutationCount()
        << " rollbacks=" << log.rollbacks() << " commands=" << reg.commandCount();
    return {out.str()};
}

}  // namespace metrics
}  // namespace engine
