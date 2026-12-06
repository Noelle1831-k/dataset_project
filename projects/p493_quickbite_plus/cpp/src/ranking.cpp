#include "app.hpp"

namespace {
const int AFFINITY_POINTS = 400;
const int QUALITY_FACTOR = 10;
const int WALLET_POINTS = 300;
const int WALLET_PENALTY_DIV = 100;
const int SPEED_POINTS = 200;
const int SPEED_DIV = 5;
}

int wallet_points(int price, int budget) {
    if (price <= budget) {
        return WALLET_POINTS;
    }
    int over = price - budget;
    int penalty = (over * 3) / WALLET_PENALTY_DIV;
    int points = WALLET_POINTS - penalty;
    if (points < 0) {
        return 0;
    }
    return points;
}

int speed_points(int prep) {
    int points = SPEED_POINTS - prep / SPEED_DIV;
    if (points < 0) {
        return 0;
    }
    return points;
}

std::string cuisine_of(Store &store, const Dish &dish) {
    Restaurant *house = store.restaurant(dish.rid);
    if (house == nullptr) {
        return "";
    }
    return house->cuisine;
}

int recommend_score(Store &store, const User &user, const Dish &dish) {
    int affinity = 0;
    if (cuisine_of(store, dish) == user.cuisine) {
        affinity = AFFINITY_POINTS;
    }
    int quality = dish.score * QUALITY_FACTOR;
    int wallet = wallet_points(dish.price, user.budget);
    int speed = speed_points(dish.prep);
    return affinity + quality + wallet + speed;
}

bool better_menu(const Dish &left, const Dish &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.price != right.price) {
        return left.price < right.price;
    }
    return left.did < right.did;
}

bool better_kit(const Dish &left, const Dish &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.prep != right.prep) {
        return left.prep < right.prep;
    }
    return left.did < right.did;
}

bool better_recommend(const RecommendRow &left, const RecommendRow &right) {
    if (left.total != right.total) {
        return left.total > right.total;
    }
    if (left.dish.score != right.dish.score) {
        return left.dish.score > right.dish.score;
    }
    if (left.dish.price != right.dish.price) {
        return left.dish.price < right.dish.price;
    }
    return left.dish.did < right.dish.did;
}

std::vector<Dish> stable_dishes(const std::vector<Dish> &items,
                                bool (*better)(const Dish &, const Dish &)) {
    std::vector<Dish> result = items;
    int index = 1;
    while (index < static_cast<int>(result.size())) {
        Dish current = result[index];
        int scan = index - 1;
        while (scan >= 0 && better(current, result[scan])) {
            result[scan + 1] = result[scan];
            scan -= 1;
        }
        result[scan + 1] = current;
        index += 1;
    }
    return result;
}

std::vector<RecommendRow> rank_recommend(Store &store, const User &user,
                                         const std::vector<Dish> &dishes) {
    std::vector<RecommendRow> rows;
    for (const auto &dish : dishes) {
        RecommendRow row;
        row.dish = dish;
        row.total = recommend_score(store, user, dish);
        rows.push_back(row);
    }
    int index = 1;
    while (index < static_cast<int>(rows.size())) {
        RecommendRow current = rows[index];
        int scan = index - 1;
        while (scan >= 0 && better_recommend(current, rows[scan])) {
            rows[scan + 1] = rows[scan];
            scan -= 1;
        }
        rows[scan + 1] = current;
        index += 1;
    }
    return rows;
}

KitPlan plan_kit(Store &store, int weeks, int budget) {
    KitPlan plan;
    plan.spend = 0;
    plan.score_sum = 0;
    std::vector<Dish> candidates = stable_dishes(store.dishes, better_kit);
    int limit = weeks * 4;
    int cursor = 0;
    while (cursor < static_cast<int>(candidates.size())) {
        if (static_cast<int>(plan.picks.size()) >= limit) {
            break;
        }
        Dish dish = candidates[cursor];
        cursor += 1;
        int line_total = dish.price * weeks;
        if (plan.spend + line_total > budget) {
            continue;
        }
        KitPick pick;
        pick.dish = dish;
        pick.qty = weeks;
        pick.line_total = line_total;
        plan.picks.push_back(pick);
        plan.spend += line_total;
        plan.score_sum += dish.score * weeks;
    }
    return plan;
}
