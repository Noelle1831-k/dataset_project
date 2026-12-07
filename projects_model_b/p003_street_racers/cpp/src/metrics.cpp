#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
int percentileIndex(int count, int percent) {
    if (count <= 0) {
        return 0;
    }
    return ((count - 1) * percent) / 100;
}

int median(vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}
}  // namespace

vector<string> engine::statistics(const Registry &registry, const Args &args) {
    const vector<string> allowed = {"class"};
    if (rejectExtra(args, allowed)) {
        return {"ERR ARG"};
    }
    string klass = "all";
    if (args.count("class") != 0) {
        const vector<string> classes = {"all", "stock", "muscle", "tuner"};
        const auto choice = decodeChoice(args.at("class"), classes);
        if (!choice) {
            return {"ERR ARG"};
        }
        klass = *choice;
    }
    int racers = 0;
    for (const Racer &racer : registry.all()) {
        if (klass == "all" || racer.klass == klass) ++racers;
    }
    vector<int> scores;
    int busts = 0;
    int best = 0;
    i64 sum = 0;
    for (const RaceResult &item : registry.results()) {
        if (klass != "all" && item.klass != klass) continue;
        scores.push_back(item.score);
        sum += item.score;
        if (item.score > best) best = item.score;
        busts += item.busted;
    }
    const int runs = static_cast<int>(scores.size());
    const int mean = runs > 0 ? static_cast<int>(sum / runs) : 0;
    const int p90 = runs > 0
        ? [&scores, runs]() {
            vector<int> ordered = scores;
            sort(ordered.begin(), ordered.end());
            return ordered[percentileIndex(runs, 90)];
        }()
        : 0;
    ostringstream out;
    out << "OK STATS racers=" << racers << " runs=" << runs
        << " mean=" << mean << " median=" << median(scores)
        << " p90=" << p90 << " best=" << best << " busts=" << busts;
    return {out.str()};
}
