#include "app.hpp"

int active_count(Store &store) {
    int total = 0;
    for (std::size_t i = 0; i < store.heroes.size(); i += 1) {
        if (store.heroes[i].active) {
            total += 1;
        }
    }
    return total;
}

long long score_total(Store &store) {
    long long total = 0;
    std::vector<Hero *> active = active_heroes(store);
    for (Hero *hero : active) {
        total += hero->score;
    }
    return total;
}

std::string stats_report(Store &store) {
    std::vector<Hero *> active = active_heroes(store);
    long long power_total = 0;
    long long total_score = 0;
    for (Hero *hero : active) {
        power_total += hero->power;
        total_score += hero->score;
    }
    int count = static_cast<int>(active.size());
    long long average = count > 0 ? power_total / count : 0;
    Hero *best = nullptr;
    for (Hero *hero : active) {
        if (best == nullptr) {
            best = hero;
        } else if (hero->score > best->score) {
            best = hero;
        } else if (hero->score == best->score && hero->id < best->id) {
            best = hero;
        }
    }
    std::string best_id = best == nullptr ? "NONE" : best->id;
    long long best_score = best == nullptr ? 0 : best->score;
    return "STATS " + std::to_string(count) + " " + std::to_string(power_total) +
        " " + std::to_string(average) + " " + std::to_string(total_score) + " " +
        best_id + " " + std::to_string(best_score);
}
