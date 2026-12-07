#include "app.hpp"
#include <algorithm>
#include <sstream>

int scoreEvent(const App &app, const Hit &hit) {
    int grid = app.grid;
    int half = grid / 2;
    int quantized = ((hit.step + half) / grid) * grid;
    if (quantized > 63) {
        quantized = 63;
    }
    int downbeat = hit.step % grid == 0 ? 20 : 0;
    int swingBonus = hit.step % 2 == 1 ? app.swing / 10 : 0;
    return hit.vel * 100 + (63 - quantized) * 5 + downbeat + swingBonus;
}

int medianValue(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

Stats computeStats(const App &app) {
    Stats stats;
    if (app.hits.empty()) {
        return stats;
    }
    stats.hits = static_cast<int>(app.hits.size());
    stats.sounds = distinctSounds(app);
    stats.steps = distinctSteps(app);
    std::vector<int> velocities;
    int minStep = 64;
    int maxStep = -1;
    for (const Hit &hit : app.hits) {
        stats.totalVel += hit.vel;
        velocities.push_back(hit.vel);
        minStep = std::min(minStep, hit.step);
        maxStep = std::max(maxStep, hit.step);
    }
    stats.meanVel = stats.totalVel / stats.hits;
    stats.medianVel = medianValue(velocities);
    stats.minStep = minStep;
    stats.maxStep = maxStep;
    stats.densityBp = stats.hits * 10000 / 64;
    return stats;
}

std::string formatStats(const Stats &stats) {
    std::ostringstream out;
    out << "S hits=" << stats.hits
        << " sounds=" << stats.sounds
        << " steps=" << stats.steps
        << " total_vel=" << stats.totalVel
        << " mean_vel=" << stats.meanVel
        << " median_vel=" << stats.medianVel
        << " min_step=" << stats.minStep
        << " max_step=" << stats.maxStep
        << " density_bp=" << stats.densityBp;
    return out.str();
}
