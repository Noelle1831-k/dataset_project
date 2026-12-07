#include "app.hpp"

namespace sm {

std::vector<std::string> cmdQuery(Store &store, UndoStack &stack,
                                  const std::vector<std::string> &tokens) {
    (void)stack;
    std::vector<std::string> reply;
    if (tokens.size() != 2) {
        reply.push_back("ERR ARGS");
        return reply;
    }
    std::string cid;
    std::string err;
    if (!parseIdArg(tokens, 1, cid, err)) {
        reply.push_back(err);
        return reply;
    }
    Car *car = store.findCar(cid);
    if (car == NULL) {
        reply.push_back("ERR NO_CAR");
        return reply;
    }
    std::string best = car->bestMs < 0 ? "-" : std::to_string(car->bestMs);
    std::string line = "CAR " + cid;
    line += " top=" + std::to_string(car->top);
    line += " accel=" + std::to_string(car->accel);
    line += " grip=" + std::to_string(car->grip);
    line += " boosts=" + std::to_string(car->boosts);
    line += " laps=" + std::to_string(car->laps);
    line += " best=" + best;
    reply.push_back(line);
    return reply;
}

std::vector<std::pair<long long, std::string> >
trackEntries(const Store &store, const std::string &tid) {
    std::vector<std::pair<long long, std::string> > entries;
    for (std::size_t i = 0; i < store.laps.size(); i += 1) {
        const Lap &lap = store.laps[i];
        if (lap.tid != tid) {
            continue;
        }
        bool seen = false;
        for (std::size_t j = 0; j < entries.size(); j += 1) {
            if (entries[j].second == lap.cid) {
                seen = true;
                if (lap.ms < entries[j].first) {
                    entries[j].first = lap.ms;
                }
                break;
            }
        }
        if (!seen) {
            entries.push_back(std::make_pair(lap.ms, lap.cid));
        }
    }
    return entries;
}

std::vector<Lap> lapsInRange(const Store &store, long long lowMs, long long highMs) {
    std::vector<Lap> picked;
    for (std::size_t i = 0; i < store.laps.size(); i += 1) {
        if (store.laps[i].ms < lowMs || store.laps[i].ms > highMs) {
            continue;
        }
        picked.push_back(store.laps[i]);
    }
    return picked;
}

std::size_t countLapsFor(const Store &store, const std::string &cid) {
    std::size_t total = 0;
    for (std::size_t i = 0; i < store.laps.size(); i += 1) {
        if (store.laps[i].cid == cid) {
            total += 1;
        }
    }
    return total;
}

}  // namespace sm
