#include "app.hpp"

namespace sm {

std::vector<long long> sortTimes(const std::vector<long long> &times) {
    std::vector<long long> ordered = times;
    for (std::size_t index = 1; index < ordered.size(); index += 1) {
        long long value = ordered[index];
        long long slot = static_cast<long long>(index) - 1;
        while (slot >= 0 && ordered[static_cast<std::size_t>(slot)] > value) {
            ordered[static_cast<std::size_t>(slot + 1)] =
                ordered[static_cast<std::size_t>(slot)];
            slot -= 1;
        }
        ordered[static_cast<std::size_t>(slot + 1)] = value;
    }
    return ordered;
}

long long medianMs(const std::vector<long long> &ordered) {
    std::size_t count = ordered.size();
    if (count == 0) {
        return -1;
    }
    std::size_t mid = count / 2;
    if (count % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

std::string dash(long long value) {
    if (value < 0) {
        return "-";
    }
    return std::to_string(value);
}

std::vector<std::string> cmdStats(Store &store, UndoStack &stack,
                                  const std::vector<std::string> &tokens) {
    (void)stack;
    std::vector<std::string> reply;
    if (tokens.size() != 1) {
        reply.push_back("ERR ARGS");
        return reply;
    }
    std::vector<long long> lengths;
    for (std::size_t i = 0; i < store.laps.size(); i += 1) {
        lengths.push_back(store.laps[i].ms);
    }
    std::vector<long long> ordered = sortTimes(lengths);
    std::size_t count = ordered.size();
    long long mean = -1;
    if (count > 0) {
        long long total = 0;
        for (std::size_t i = 0; i < ordered.size(); i += 1) {
            total += ordered[i];
        }
        mean = total / static_cast<long long>(count);
    }
    long long best = count > 0 ? ordered[0] : -1;
    long long worst = count > 0 ? ordered[count - 1] : -1;
    std::string line = "STATS cars=" + std::to_string(store.cars.size());
    line += " tracks=" + std::to_string(store.tracks.size());
    line += " laps=" + std::to_string(count);
    line += " mean=" + dash(mean);
    line += " median=" + dash(medianMs(ordered));
    line += " best=" + dash(best);
    line += " worst=" + dash(worst);
    reply.push_back(line);
    return reply;
}

}  // namespace sm
