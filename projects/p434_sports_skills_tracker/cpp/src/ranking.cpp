#include "app.hpp"

static bool rank_less(const Skill *left, const Skill *right) {
    if (left->total_points != right->total_points) {
        return left->total_points > right->total_points;
    }
    if (left->best != right->best) {
        return left->best > right->best;
    }
    if (left->total_reps != right->total_reps) {
        return left->total_reps > right->total_reps;
    }
    return left->sid < right->sid;
}

std::vector<const Skill *> ranked(const Store &store, const std::string *category) {
    std::vector<const Skill *> pool;
    for (std::size_t i = 0; i < store.skills.size(); ++i) {
        const Skill &skill = store.skills[i];
        if (category != NULL && skill.category != *category) {
            continue;
        }
        pool.push_back(&skill);
    }
    std::sort(pool.begin(), pool.end(), rank_less);
    return pool;
}

std::vector<std::string> top_lines(Store &store, int k, const std::string *category) {
    std::vector<const Skill *> pool = ranked(store, category);
    std::vector<std::string> rows;
    int limit = k;
    if (limit > (int)pool.size()) {
        limit = (int)pool.size();
    }
    for (int pos = 0; pos < limit; ++pos) {
        const Skill *skill = pool[(std::size_t)pos];
        rows.push_back("R " + std::to_string(pos + 1) + " " + skill->sid + " " +
                       std::to_string(skill->total_points) + " " + std::to_string(skill->best) +
                       " " + std::to_string(progress_of(*skill)));
    }
    rows.push_back("END TOP " + std::to_string(rows.size()));
    return rows;
}

std::string best_id(const Store &store) {
    std::vector<const Skill *> pool = ranked(store, NULL);
    if (pool.empty()) {
        return "-";
    }
    return pool[0]->sid;
}
