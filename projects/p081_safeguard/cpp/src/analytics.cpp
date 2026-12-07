#include "app.hpp"

#include <algorithm>

namespace sg {
namespace analytics {

std::string stats_line(const State& state) {
    int total = static_cast<int>(state.devices.size());
    int active = query::count_status(state, 0);
    int quarantined = query::count_status(state, 1);
    int scans = 0;
    int risk_sum = 0;
    int trust_sum = 0;
    int max_risk = 0;
    std::vector<int> risks;
    for (std::size_t i = 0; i < state.devices.size(); i += 1) {
        const Device& device = state.devices[i];
        scans += device.scans;
        risk_sum += device.risk;
        trust_sum += device.trust;
        risks.push_back(device.risk);
        if (device.risk > max_risk) {
            max_risk = device.risk;
        }
    }
    int risk_avg = total > 0 ? risk_sum / total : 0;
    int trust_avg = total > 0 ? trust_sum / total : 0;
    int median = 0;
    if (total > 0) {
        std::sort(risks.begin(), risks.end());
        median = risks[static_cast<std::size_t>((total - 1) / 2)];
    }
    std::string line = "STATS " + std::to_string(total);
    line += " " + std::to_string(active);
    line += " " + std::to_string(quarantined);
    line += " " + std::to_string(scans);
    line += " " + std::to_string(risk_sum);
    line += " " + std::to_string(risk_avg);
    line += " " + std::to_string(trust_avg);
    line += " " + std::to_string(max_risk);
    line += " " + std::to_string(median);
    return line;
}

}
}
