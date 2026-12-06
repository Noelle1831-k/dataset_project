#include "app.hpp"

namespace city {
namespace ranking {

bool rankLess(const Racer &left, const Racer &right) {
    if (left.finished != right.finished) {
        return left.finished;
    }
    if (left.finished) {
        if (left.finish_tick != right.finish_tick) {
            return left.finish_tick < right.finish_tick;
        }
        return left.rid < right.rid;
    }
    if (left.progress != right.progress) {
        return left.progress > right.progress;
    }
    return left.rid < right.rid;
}

std::vector<Racer> ranked(const RaceState &state) {
    std::vector<Racer> ordered = state.racers;
    std::sort(ordered.begin(), ordered.end(), rankLess);
    return ordered;
}

int leaderId(const RaceState &state) {
    if (state.racers.empty()) {
        return -1;
    }
    const Racer *best = &state.racers[0];
    for (std::size_t index = 1; index < state.racers.size(); index += 1) {
        if (rankLess(state.racers[index], *best)) {
            best = &state.racers[index];
        }
    }
    return best->rid;
}

int finishedCount(const RaceState &state) {
    int count = 0;
    for (std::size_t index = 0; index < state.racers.size(); index += 1) {
        if (state.racers[index].finished) {
            count += 1;
        }
    }
    return count;
}

int bestProgress(const RaceState &state) {
    int best = 0;
    for (std::size_t index = 0; index < state.racers.size(); index += 1) {
        if (state.racers[index].progress > best) {
            best = state.racers[index].progress;
        }
    }
    return best;
}

void printRank(const RaceState &state, int limit) {
    std::vector<Racer> ordered = ranked(state);
    int shown = limit;
    if (shown > static_cast<int>(ordered.size())) {
        shown = static_cast<int>(ordered.size());
    }
    std::cout << "RANK " << shown << std::endl;
    for (int place = 1; place <= shown; place += 1) {
        const Racer &racer = ordered[place - 1];
        const char *status = racer.finished ? "FIN" : "RUN";
        std::cout << place << " " << racer.rid << " " << racer.progress << " " << status << std::endl;
    }
}

}
}
