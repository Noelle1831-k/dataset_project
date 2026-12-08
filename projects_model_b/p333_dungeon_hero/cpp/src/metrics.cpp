#include "common.hpp"

using namespace std;
using namespace engine;

Stats engine::met_calculate(const vector<Hero> &heroes) {
    vector<i64> scores;
    scores.reserve(heroes.size());
    for (const Hero &hero : heroes) {
        scores.push_back(hero.score);
    }
    sort(scores.begin(), scores.end());
    Stats stats;
    stats.n = static_cast<i64>(scores.size());
    for (i64 score : scores) {
        stats.sum += score;
    }
    stats.mean = stats.sum / stats.n;
    i64 middle = stats.n / 2;
    if (stats.n % 2 != 0) {
        stats.median = scores[static_cast<size_t>(middle)];
    } else {
        stats.median = (scores[static_cast<size_t>(middle - 1)]
                        + scores[static_cast<size_t>(middle)]) / 2;
    }
    stats.p90 = scores[static_cast<size_t>((stats.n - 1) * 9 / 10)];
    i64 deviations = 0;
    for (i64 score : scores) {
        deviations += score > stats.mean ? score - stats.mean : stats.mean - score;
    }
    stats.mad = deviations / stats.n;
    for (i64 score : scores) {
        if (score > stats.mean + 2 * stats.mad) {
            stats.outliers += 1;
        }
    }
    stats.min = scores.front();
    stats.max = scores.back();
    return stats;
}

string engine::met_hero(const Hero &hero) {
    return "HERO id=" + hero.id + " class=" + hero.cls + " status="
        + dom_status_name(hero.status) + " hp=" + to_string(hero.hp)
        + " score=" + to_string(hero.score);
}

string engine::met_rank(i64 index, const Hero &hero) {
    return "RANK " + to_string(index) + " id=" + hero.id + " class=" + hero.cls
        + " score=" + to_string(hero.score) + " gold=" + to_string(hero.gold)
        + " hp=" + to_string(hero.hp);
}

string engine::met_report(const Hero &hero) {
    return "REPORT id=" + hero.id + " class=" + hero.cls + " status="
        + dom_status_name(hero.status) + " hp=" + to_string(hero.hp)
        + " max_hp=" + to_string(hero.max_hp) + " atk=" + to_string(hero.atk)
        + " def=" + to_string(hero.def) + " gold=" + to_string(hero.gold)
        + " floor=" + to_string(hero.floor) + " turns=" + to_string(hero.turns)
        + " kills=" + to_string(hero.kills) + " score=" + to_string(hero.score);
}

string engine::met_stats(const Stats &stats) {
    return "STATS n=" + to_string(stats.n) + " sum=" + to_string(stats.sum)
        + " mean=" + to_string(stats.mean) + " median=" + to_string(stats.median)
        + " p90=" + to_string(stats.p90) + " mad=" + to_string(stats.mad)
        + " outliers=" + to_string(stats.outliers) + " min=" + to_string(stats.min)
        + " max=" + to_string(stats.max);
}
