#include "common.hpp"

using namespace std;
using namespace engine;

Stats engine::met_summarize(const vector<Hero>& heroes) {
    Stats stats;
    vector<i64> scores;
    i64 total = 0;
    for (const Hero& hero : heroes) {
        total += hero.score;
        scores.push_back(hero.score);
        if (hero.score > stats.max_score) {
            stats.max_score = hero.score;
        }
    }
    stats.count = static_cast<i64>(scores.size());
    if (scores.empty()) {
        return stats;
    }
    sort(scores.begin(), scores.end());
    stats.avg = total / stats.count;
    stats.median = scores[(scores.size() - 1) / 2];
    return stats;
}

string engine::met_summary_line(const Stats& stats) {
    return "FILTER count=" + to_string(stats.count) + " avg_score=" + to_string(stats.avg) +
           " median_score=" + to_string(stats.median) + " max_score=" + to_string(stats.max_score);
}

string engine::met_hero_line(const Hero& hero) {
    return "HERO id=" + hero.id + " cell=" + to_string(hero.cell) + " hp=" + to_string(hero.hp) +
           " power=" + to_string(hero.power) + " armor=" + to_string(hero.armor) +
           " kills=" + to_string(hero.kills) + " score=" + to_string(hero.score) +
           " status=" + dom_status_name(hero.fallen);
}

string engine::met_rank_line(size_t index, const Hero& hero) {
    return "RANK n=" + to_string(index) + " id=" + hero.id + " score=" + to_string(hero.score) +
           " kills=" + to_string(hero.kills);
}
