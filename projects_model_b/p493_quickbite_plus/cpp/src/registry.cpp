#include "common.hpp"

namespace engine {

bool Registry::add(const Dish &dish) {
    if (dishes_.count(dish.id) != 0) {
        return false;
    }
    dishes_.emplace(dish.id, dish);
    ++mutations_;
    return true;
}

const Dish *Registry::get(const std::string &id) const {
    const auto found = dishes_.find(id);
    return found == dishes_.end() ? nullptr : &found->second;
}

Dish *Registry::getMutable(const std::string &id) {
    auto found = dishes_.find(id);
    return found == dishes_.end() ? nullptr : &found->second;
}

bool Registry::remove(const std::string &id) {
    auto found = dishes_.find(id);
    if (found == dishes_.end()) {
        return false;
    }
    dishes_.erase(found);
    ++mutations_;
    return true;
}

void Registry::setPlan(const Plan &plan) {
    plans_[plan.user] = plan;
    ++mutations_;
}

std::vector<Dish> Registry::activeDishes() const {
    std::vector<Dish> rows;
    for (const auto &entry : dishes_) {
        if (entry.second.active == 1) {
            rows.push_back(entry.second);
        }
    }
    std::sort(rows.begin(), rows.end(), [](const Dish &left, const Dish &right) {
        return left.id < right.id;
    });
    return rows;
}

std::vector<Dish> Registry::orderedDishes() const {
    std::vector<Dish> rows;
    rows.reserve(dishes_.size());
    for (const auto &entry : dishes_) {
        rows.push_back(entry.second);
    }
    std::sort(rows.begin(), rows.end(), [](const Dish &left, const Dish &right) {
        return left.id < right.id;
    });
    return rows;
}

std::size_t Registry::dishCount() const {
    return dishes_.size();
}

std::size_t Registry::planCount() const {
    return plans_.size();
}

void Registry::noteCommand() {
    ++commands_;
}

void Registry::noteMutation() {
    ++mutations_;
}

i64 Registry::commandCount() const {
    return commands_;
}

i64 Registry::mutationCount() const {
    return mutations_;
}

Snapshot Registry::capture() const {
    Snapshot state;
    state.dishes = orderedDishes();
    for (const auto &entry : plans_) {
        state.plans.push_back(entry.second);
    }
    std::sort(state.plans.begin(), state.plans.end(), [](const Plan &left, const Plan &right) {
        return left.user < right.user;
    });
    return state;
}

void Registry::restore(const Snapshot &snapshot) {
    dishes_.clear();
    plans_.clear();
    for (const Dish &dish : snapshot.dishes) {
        dishes_[dish.id] = dish;
    }
    for (const Plan &plan : snapshot.plans) {
        plans_[plan.user] = plan;
    }
}

}  // namespace engine
