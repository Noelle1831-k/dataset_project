#include "common.hpp"

namespace engine {
namespace {

std::string top_label(const std::vector<std::string> &labels) {
    std::map<std::string, i64> counts;
    for (const std::string &label : labels) {
        ++counts[label];
    }
    std::string winner;
    i64 best = -1;
    for (const auto &pair : counts) {
        if (pair.second > best) {
            winner = pair.first;
            best = pair.second;
        }
    }
    return winner;
}

}  // namespace

Result met_report(const std::vector<Event> &events) {
    if (events.empty()) {
        return fail(Status::Empty);
    }
    std::vector<i64> velocities;
    std::vector<std::string> chords;
    std::vector<std::string> qualities;
    i64 total_beats = 0;
    i64 total_velocity = 0;
    for (const Event &event : events) {
        velocities.push_back(event.velocity);
        chords.push_back(event.chord);
        qualities.push_back(event.quality);
        total_beats += event.beats;
        total_velocity += event.velocity;
    }
    std::sort(velocities.begin(), velocities.end());
    const std::size_t count = events.size();
    i64 median = 0;
    if (count % 2 == 1) {
        median = velocities[count / 2];
    } else {
        median = (velocities[count / 2 - 1] + velocities[count / 2]) / 2;
    }
    const std::string line = "REPORT count=" + std::to_string(count)
        + " total_beats=" + std::to_string(total_beats)
        + " mean_velocity=" + std::to_string(total_velocity / static_cast<i64>(count))
        + " median_velocity=" + std::to_string(median)
        + " min_velocity=" + std::to_string(velocities.front())
        + " max_velocity=" + std::to_string(velocities.back())
        + " top_chord=" + top_label(chords)
        + " top_quality=" + top_label(qualities);
    return Result{Status::Ok, std::vector<std::string>{line}};
}

}  // namespace engine
