#include "app.hpp"

namespace city {
namespace mutations {

struct Before {
    int rid;
    int progress;
    bool finished;
};

int beforeProgress(const std::vector<Before> &before, int rid) {
    for (std::size_t index = 0; index < before.size(); index += 1) {
        if (before[index].rid == rid) {
            return before[index].progress;
        }
    }
    return 0;
}

int draftBonus(const Racer &racer, const std::vector<Before> &before) {
    for (std::size_t index = 0; index < before.size(); index += 1) {
        if (before[index].rid == racer.rid || before[index].finished) {
            continue;
        }
        int gap = before[index].progress - beforeProgress(before, racer.rid);
        if (gap > 0 && gap <= 120) {
            return 10;
        }
    }
    return 0;
}

std::string addRacer(RaceState &state, int rid, const std::string &name,
                     int speed, int handling, int stamina) {
    if (!state.initialized) {
        return "STATE";
    }
    if (static_cast<int>(state.racers.size()) >= state.capacity) {
        return "FULL";
    }
    if (store::findRacer(state, rid) != nullptr) {
        return "DUP";
    }
    Racer racer;
    racer.rid = rid;
    racer.name = name;
    racer.speed = speed;
    racer.handling = handling;
    racer.stamina = stamina;
    racer.progress = 0;
    racer.finished = false;
    racer.finish_tick = 0;
    state.racers.push_back(racer);
    return "";
}

std::string deleteRacer(RaceState &state, int rid) {
    if (!state.initialized) {
        return "STATE";
    }
    if (!store::removeRacer(state, rid)) {
        return "NOTFOUND";
    }
    return "";
}

std::string stepRace(RaceState &state, int ticks) {
    if (!state.initialized) {
        return "STATE";
    }
    if (ticks < 1 || ticks > 200) {
        return "ARG";
    }
    for (int tick = 0; tick < ticks; tick += 1) {
        std::vector<Before> before;
        before.reserve(state.racers.size());
        for (std::size_t index = 0; index < state.racers.size(); index += 1) {
            Before item;
            item.rid = state.racers[index].rid;
            item.progress = state.racers[index].progress;
            item.finished = state.racers[index].finished;
            before.push_back(item);
        }
        int absoluteTick = state.elapsed + 1;
        for (std::size_t index = 0; index < state.racers.size(); index += 1) {
            Racer &racer = state.racers[index];
            if (racer.finished) {
                continue;
            }
            int bonus = draftBonus(racer, before);
            int penalty = 0;
            if ((absoluteTick + racer.rid) % 5 == 0) {
                penalty = 40 - racer.handling * 3;
                if (penalty < 0) {
                    penalty = 0;
                }
            }
            int gain = racer.speed + racer.stamina / 20 - penalty + bonus;
            if (gain < 1) {
                gain = 1;
            }
            racer.progress += gain;
            if (racer.stamina > 0) {
                racer.stamina -= 1;
            }
            if (racer.progress >= TRACK_LEN && !racer.finished) {
                racer.finished = true;
                racer.finish_tick = absoluteTick;
            }
        }
        state.elapsed += 1;
    }
    return "";
}

}
}
