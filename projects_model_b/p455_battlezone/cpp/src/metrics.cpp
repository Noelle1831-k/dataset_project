#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::median(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    return values[(values.size() - 1) / 2];
}

vector<string> engine::summary_lines(const Registry &repo) {
    auto living = repo.alive();
    auto every = repo.all();
    i64 hp_sum = 0, kills = 0, shots = 0, score_sum = 0, score_max = 0;
    vector<i64> hp_values;
    for (const Tank *tank : every) {
        kills += tank->kills;
        shots += tank->shots;
        score_sum += tank->score;
        score_max = max(score_max, tank->score);
    }
    for (const Tank *tank : living) {
        hp_sum += tank->hp;
        hp_values.push_back(tank->hp);
    }
    i64 hp_mean = living.empty() ? 0 : hp_sum / static_cast<i64>(living.size());
    string arena = "ARENA size=" + to_string(repo.size()) + " turn=" + to_string(repo.turn()) +
                   " total=" + to_string(repo.count()) + " alive=" + to_string(living.size());
    string stats = "STATS kills=" + to_string(kills) + " shots=" + to_string(shots) +
                   " hp_sum=" + to_string(hp_sum) + " hp_mean=" + to_string(hp_mean) +
                   " hp_median=" + to_string(median(hp_values)) +
                   " score_sum=" + to_string(score_sum) + " score_max=" + to_string(score_max);
    return {arena, stats};
}

vector<string> engine::ranking_lines(const vector<const Tank *> &rows) {
    vector<string> lines;
    for (size_t index = 0; index < rows.size(); ++index) {
        const Tank *tank = rows[index];
        lines.push_back("RANK rank=" + to_string(index + 1) + " id=" + tank->ident +
                        " kills=" + to_string(tank->kills) + " score=" + to_string(tank->score) +
                        " hp=" + to_string(tank->hp));
    }
    return lines;
}
