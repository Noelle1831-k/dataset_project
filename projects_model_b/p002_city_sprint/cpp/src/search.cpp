#include "common.hpp"

using namespace std;
using namespace engine;

vector<Racer> engine::filterRacers(const Repository &repository, const FilterSpec &spec) {
    vector<Racer> matches;
    for (const Racer &racer : repository.all()) {
        if (spec.hasStatus && racer.status != spec.status) continue;
        if (spec.hasCar && racer.car != spec.car) continue;
        if (spec.hasMinNet && netOf(racer) < spec.minNet) continue;
        matches.push_back(racer);
    }
    return matches;
}

vector<LeaderRow> engine::leaderRows(const Repository &repository, Metric metric, int limit) {
    vector<Racer> rows = repository.all();
    if (metric == Metric::Best) {
        rows.erase(remove_if(rows.begin(), rows.end(),
            [](const Racer &racer) { return racer.runs == 0; }), rows.end());
        sort(rows.begin(), rows.end(), [](const Racer &left, const Racer &right) {
            if (left.bestMs != right.bestMs) return left.bestMs < right.bestMs;
            return left.id < right.id;
        });
    } else if (metric == Metric::Runs) {
        sort(rows.begin(), rows.end(), [](const Racer &left, const Racer &right) {
            if (left.runs != right.runs) return left.runs > right.runs;
            return left.id < right.id;
        });
    } else {
        sort(rows.begin(), rows.end(), [](const Racer &left, const Racer &right) {
            if (netOf(left) != netOf(right)) return netOf(left) > netOf(right);
            return left.id < right.id;
        });
    }
    if (limit < static_cast<int>(rows.size())) rows.resize(static_cast<size_t>(limit));
    vector<LeaderRow> output;
    for (const Racer &racer : rows) {
        i64 value = metric == Metric::Best ? racer.bestMs
            : metric == Metric::Runs ? racer.runs : netOf(racer);
        output.push_back(LeaderRow{racer, value});
    }
    return output;
}

string engine::carOfField(const Repository &repository) {
    if (repository.size() == 0) return "NONE";
    Car choices[] = {Car::Viper, Car::Phantom, Car::Comet, Car::Titan};
    int counts[] = {0, 0, 0, 0};
    for (const Racer &racer : repository.all()) {
        for (int index = 0; index < 4; ++index) {
            if (racer.car == choices[index]) counts[index] += 1;
        }
    }
    int winner = 0;
    for (int index = 1; index < 4; ++index) {
        if (counts[index] > counts[winner]
            || (counts[index] == counts[winner]
                && carName(choices[index]) < carName(choices[winner]))) {
            winner = index;
        }
    }
    return carName(choices[winner]);
}
