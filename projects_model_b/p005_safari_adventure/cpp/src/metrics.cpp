#include "common.hpp"

using namespace std;
using namespace engine;

Metrics engine::calculate_metrics(const vector<Sighting> &items) {
    vector<i64> values;
    for (const Sighting &item : items) values.push_back(item.value());
    sort(values.begin(), values.end());
    Metrics stats;
    stats.count = static_cast<i64>(values.size());
    for (i64 value : values) stats.total_value += value;
    if (stats.count > 0) {
        stats.mean_value = stats.total_value / stats.count;
        i64 middle = stats.count / 2;
        if (stats.count % 2 == 1) {
            stats.median_value = values[static_cast<size_t>(middle)];
        } else {
            stats.median_value =
                (values[static_cast<size_t>(middle - 1)] +
                 values[static_cast<size_t>(middle)]) / 2;
        }
        stats.top_value = values.back();
    }
    for (const Sighting &item : items) {
        if (item.conservation > 0) ++stats.conserved;
        if (item.photos > 0) ++stats.photographed;
    }
    return stats;
}

vector<string> engine::format_query(const vector<Sighting> &items) {
    vector<string> lines;
    lines.push_back("COUNT " + to_string(items.size()));
    for (const Sighting &item : items) {
        lines.push_back("SIGHTING id=" + to_string(item.id) + " species=" + item.species +
                        " zone=" + item.zone + " count=" + to_string(item.count) +
                        " distance=" + to_string(item.distance) + " value=" +
                        to_string(item.value()) + " photos=" + to_string(item.photos) +
                        " conservation=" + to_string(item.conservation));
    }
    return lines;
}

vector<string> engine::render_report(const OperationEngine &engine) {
    vector<Sighting> items = engine.registry.all();
    Metrics stats = calculate_metrics(items);
    string state = "STATE turn=" + to_string(engine.turn) + " energy=" +
                    to_string(engine.energy) + " supplies=" + to_string(engine.supplies) +
                    " days=" + to_string(engine.days) + " credits=" +
                    to_string(engine.credits) + " conservation=" +
                    to_string(engine.conservation) + " sightings=" +
                    to_string(engine.registry.count()) + " photos=" +
                    to_string(engine.photos_total);
    string summary = "STATS count=" + to_string(stats.count) + " total_value=" +
                     to_string(stats.total_value) + " mean_value=" +
                     to_string(stats.mean_value) + " median_value=" +
                     to_string(stats.median_value) + " top_value=" +
                     to_string(stats.top_value) + " conserved=" +
                     to_string(stats.conserved) + " photographed=" +
                     to_string(stats.photographed);
    return {state, summary};
}
