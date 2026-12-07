#include "app.hpp"

// Aggregate statistics over all registered drivers.

namespace analytics {

static bool driverLess(const Driver *a, const Driver *b) {
    if (a->best_total != b->best_total) {
        return a->best_total < b->best_total;
    }
    return a->id < b->id;
}

std::string doStats(const Garage &garage, const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return "ERR SYNTAX";
    }
    int runs = 0;
    int boost = 0;
    std::vector<const Driver *> completed;
    for (std::size_t i = 0; i < garage.drivers.size(); i += 1) {
        const Driver &drv = garage.drivers[i];
        runs += drv.runs;
        boost += drv.boost;
        if (drv.runs > 0 && drv.best_total >= 0) {
            completed.push_back(&drv);
        }
    }
    std::sort(completed.begin(), completed.end(), driverLess);
    int total_ms = 0;
    for (std::size_t i = 0; i < completed.size(); i += 1) {
        total_ms += completed[i]->best_total;
    }
    int mean = 0;
    int median = 0;
    std::string fastest = "-";
    int fastest_lap = 0;
    if (!completed.empty()) {
        int count = static_cast<int>(completed.size());
        mean = total_ms / count;
        int mid = count / 2;
        if (count % 2 == 1) {
            median = completed[mid]->best_total;
        } else {
            median = (completed[mid - 1]->best_total + completed[mid]->best_total) / 2;
        }
        fastest = completed[0]->id;
        fastest_lap = completed[0]->best_lap;
        for (const Driver *drv : completed) {
            if (drv->best_lap >= 0 && drv->best_lap < fastest_lap) {
                fastest_lap = drv->best_lap;
            }
        }
    }
    return "STATS drivers=" + std::to_string(garage.drivers.size()) +
           " completed=" + std::to_string(completed.size()) +
           " runs=" + std::to_string(runs) +
           " mean=" + std::to_string(mean) +
           " median=" + std::to_string(median) +
           " fastest=" + fastest +
           " fastest_lap=" + std::to_string(fastest_lap) +
           " boost=" + std::to_string(boost);
}

}
