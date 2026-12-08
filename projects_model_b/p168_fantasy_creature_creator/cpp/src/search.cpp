#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::sort_key_known(const string &key) {
    return key == "score" || key == "rarity" || key == "gen";
}

static i64 primary_value(const Creature &creature, const FilterOptions &options) {
    if (options.sort_key == "rarity") {
        return rarity(creature);
    }
    if (options.sort_key == "gen") {
        return creature.gen;
    }
    return score_of(creature);
}

vector<const Creature *> engine::select(const vector<Creature> &population,
                                        const FilterOptions &options) {
    vector<const Creature *> rows;
    for (const Creature &creature : population) {
        i64 value = score_of(creature);
        if (!options.cid.empty() && creature.cid != options.cid) {
            continue;
        }
        if (!options.species.empty() && creature.species != options.species) {
            continue;
        }
        if (options.has_min && value < options.min_score) {
            continue;
        }
        if (options.has_max && value > options.max_score) {
            continue;
        }
        rows.push_back(&creature);
    }
    sort(rows.begin(), rows.end(), [&options](const Creature *left, const Creature *right) {
        i64 a = primary_value(*left, options);
        i64 b = primary_value(*right, options);
        if (a != b) {
            return options.descending ? a > b : a < b;
        }
        if (left->name != right->name) {
            return left->name < right->name;
        }
        return left->cid < right->cid;
    });
    if (options.limit > 0 && rows.size() > static_cast<size_t>(options.limit)) {
        rows.resize(static_cast<size_t>(options.limit));
    }
    return rows;
}

vector<const Creature *> engine::leaderboard(const vector<Creature> &population, i64 k) {
    vector<const Creature *> rows;
    rows.reserve(population.size());
    for (const Creature &creature : population) {
        rows.push_back(&creature);
    }
    sort(rows.begin(), rows.end(), [](const Creature *left, const Creature *right) {
        i64 a = score_of(*left);
        i64 b = score_of(*right);
        if (a != b) {
            return a > b;
        }
        if (left->name != right->name) {
            return left->name < right->name;
        }
        return left->cid < right->cid;
    });
    if (rows.size() > static_cast<size_t>(k)) {
        rows.resize(static_cast<size_t>(k));
    }
    return rows;
}

vector<string> engine::render_filter(const vector<const Creature *> &rows) {
    vector<string> lines;
    for (const Creature *creature : rows) {
        lines.push_back(describe(*creature));
    }
    lines.push_back("FILTER matched=" + to_string(static_cast<i64>(rows.size())));
    return lines;
}

vector<string> engine::render_leaderboard(const vector<const Creature *> &rows) {
    vector<string> lines;
    i64 position = 1;
    for (const Creature *creature : rows) {
        lines.push_back("RANK pos=" + to_string(position) + " id=" + creature->cid
            + " score=" + to_string(score_of(*creature)));
        position += 1;
    }
    lines.push_back("LEADERBOARD count=" + to_string(static_cast<i64>(rows.size())));
    return lines;
}
