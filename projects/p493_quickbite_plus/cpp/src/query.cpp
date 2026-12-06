#include "app.hpp"

std::vector<std::string> menu_lines(Store &store, const std::string &rid, int max_price, int limit) {
    std::vector<Dish> pool;
    for (const auto &dish : store.dishes) {
        if (dish.rid != rid) {
            continue;
        }
        if (dish.price > max_price) {
            continue;
        }
        pool.push_back(dish);
    }
    std::vector<Dish> ranked = stable_dishes(pool, better_menu);
    std::vector<std::string> rows;
    for (int index = 0; index < static_cast<int>(ranked.size()) && index < limit; index += 1) {
        const Dish &dish = ranked[index];
        std::string line = "DISH " + dish.did + " " + dish.rid + " " + dish.name + " " +
                           std::to_string(dish.price) + " " + std::to_string(dish.score) + " " +
                           std::to_string(dish.prep);
        rows.push_back(line);
    }
    return rows;
}

std::vector<std::string> recommend_lines(Store &store, const User &user, int k) {
    std::vector<RecommendRow> ranked = rank_recommend(store, user, store.dishes);
    std::vector<std::string> rows;
    int count = 0;
    for (const auto &entry : ranked) {
        if (count >= k) {
            break;
        }
        std::string line = "REC " + entry.dish.did + " " + std::to_string(entry.total) + " " +
                           std::to_string(entry.dish.price) + " " + std::to_string(entry.dish.score);
        rows.push_back(line);
        count += 1;
    }
    return rows;
}

std::vector<std::string> kit_lines(Store &store, int weeks, int budget) {
    KitPlan plan = plan_kit(store, weeks, budget);
    std::vector<std::string> rows;
    for (const auto &pick : plan.picks) {
        std::string line = "ITEM " + pick.dish.did + " " + std::to_string(pick.qty) + " " +
                           std::to_string(pick.line_total);
        rows.push_back(line);
    }
    std::string tail = "END " + std::to_string(static_cast<int>(plan.picks.size())) + " " +
                       std::to_string(plan.spend) + " " + std::to_string(plan.score_sum);
    rows.push_back(tail);
    return rows;
}
