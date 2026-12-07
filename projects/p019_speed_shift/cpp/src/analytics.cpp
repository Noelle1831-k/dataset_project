#include "app.hpp"

#include <algorithm>

namespace analytics {

ll median(const std::vector<ll> &values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<ll> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    size_t n = ordered.size();
    if (n % 2 == 1) {
        return ordered[n / 2];
    }
    ll low = ordered[n / 2 - 1];
    ll high = ordered[n / 2];
    return (low + high) / 2;
}

std::vector<std::string> statsCommand(Engine &engine, const std::vector<std::string> &tokens) {
    if (tokens.size() > 1) {
        throw parser::CliError{"EXTRA_ARGS"};
    }
    size_t n = engine.races.size();
    ll totalTime = 0;
    ll totalScore = 0;
    ll totalWear = 0;
    ll best = 0;
    std::vector<ll> times;
    for (size_t i = 0; i < n; i += 1) {
        const Race &race = engine.races[i];
        totalTime += race.time;
        totalScore += race.score;
        totalWear += race.wear;
        times.push_back(race.time);
        if (race.score > best) {
            best = race.score;
        }
    }
    ll meanTime = 0;
    ll meanScore = 0;
    if (n > 0) {
        meanTime = totalTime / static_cast<ll>(n);
        meanScore = totalScore / static_cast<ll>(n);
    }
    return {"STATS races=" + std::to_string(n) +
            " cars=" + std::to_string(engine.cars.size()) +
            " tracks=" + std::to_string(engine.tracks.size()) +
            " total_time=" + std::to_string(totalTime) +
            " mean_time=" + std::to_string(meanTime) +
            " median_time=" + std::to_string(median(times)) +
            " best_score=" + std::to_string(best) +
            " mean_score=" + std::to_string(meanScore) +
            " wear=" + std::to_string(totalWear)};
}

std::vector<std::string> stateCommand(Engine &engine, const std::vector<std::string> &tokens) {
    if (tokens.size() > 1) {
        throw parser::CliError{"EXTRA_ARGS"};
    }
    std::vector<std::string> lines;
    lines.push_back("STATE cars=" + std::to_string(engine.cars.size()) +
                    " tracks=" + std::to_string(engine.tracks.size()) +
                    " races=" + std::to_string(engine.races.size()));
    for (size_t i = 0; i < engine.cars.size(); i += 1) {
        const Car &car = engine.cars[i];
        lines.push_back("CAR " + car.id + " " + std::to_string(car.top) + " " +
                        std::to_string(car.accel) + " " + std::to_string(car.handling) +
                        " races=" + std::to_string(car.races) +
                        " best=" + std::to_string(car.best) +
                        " wear=" + std::to_string(car.wear));
    }
    for (size_t i = 0; i < engine.tracks.size(); i += 1) {
        const Track &track = engine.tracks[i];
        lines.push_back("TRACK " + track.id + " " + std::to_string(track.length) + " " +
                        std::to_string(track.corners) + " runs=" + std::to_string(track.runs));
    }
    return lines;
}

}  // namespace analytics
