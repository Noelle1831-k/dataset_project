#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> TRACKS = {"city", "desert", "alpine"};
const vector<string> VEHICLES = {"bolt", "comet", "titan"};

i64 median_of(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

}  // namespace

namespace engine {

vector<string> report(Registry& registry, const Params& params, i64 tick) {
    reject_extra(params, {"track", "vehicle"});
    bool has_track = params.count("track") != 0;
    bool has_vehicle = params.count("vehicle") != 0;
    string track = has_track ? parse_choice(params.at("track"), TRACKS) : "";
    string vehicle = has_vehicle ? parse_choice(params.at("vehicle"), VEHICLES) : "";
    vector<const Racer*> scope;
    for (const Racer* racer : registry.view()) {
        if (has_track && racer->track != track) {
            continue;
        }
        if (has_vehicle && racer->vehicle != vehicle) {
            continue;
        }
        scope.push_back(racer);
    }
    i64 total = 0;
    i64 active = 0;
    i64 finished = 0;
    vector<i64> progress_values;
    const Racer* best = nullptr;
    for (const Racer* racer : scope) {
        total += racer->progress;
        progress_values.push_back(racer->progress);
        if (racer->status == "active") {
            active += 1;
        } else {
            finished += 1;
        }
        if (best == nullptr || racer->progress > best->progress ||
            (racer->progress == best->progress && racer->racer_id < best->racer_id)) {
            best = racer;
        }
    }
    i64 count = static_cast<i64>(scope.size());
    i64 average = count == 0 ? 0 : total / count;
    string best_id = best == nullptr ? "-" : best->racer_id;
    i64 best_progress = best == nullptr ? 0 : best->progress;
    ostringstream output;
    output << "REPORT racers=" << count << " active=" << active
           << " finished=" << finished << " avg_progress=" << average
           << " median_progress=" << median_of(progress_values)
           << " best_id=" << best_id << " best_progress=" << best_progress
           << " ticks=" << tick;
    return {output.str()};
}

}  // namespace engine
