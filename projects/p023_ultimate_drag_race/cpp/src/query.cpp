#include "app.hpp"

std::string formatLane(const Engine &eng, const Race &race, int lane) {
    const Car &car = lane == 0 ? eng.cars[static_cast<std::size_t>(race.ia)]
                               : eng.cars[static_cast<std::size_t>(race.ib)];
    int pos = lane == 0 ? race.posA : race.posB;
    int speed = lane == 0 ? race.spdA : race.spdB;
    int boost = lane == 0 ? race.boostA : race.boostB;
    return "LANE " + car.id + " " + std::to_string(pos) + " " + std::to_string(speed) +
           " " + std::to_string(boost) + " " + std::to_string(car.nitro);
}

std::vector<std::string> doState(Engine &eng, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return {"ERR SYNTAX"};
    }
    if (eng.trackLen <= 0 && !eng.hasRace) {
        return {"STATE IDLE 0"};
    }
    std::vector<std::string> out;
    if (!eng.hasRace) {
        out.push_back("STATE IDLE " + std::to_string(eng.trackLen));
        return out;
    }
    if (eng.race.active) {
        out.push_back("STATE ACTIVE " + std::to_string(eng.trackLen) + " " +
                      std::to_string(eng.race.ticks));
    } else {
        out.push_back("STATE DONE " + std::to_string(eng.trackLen) + " " + eng.race.winner +
                      " " + std::to_string(eng.race.time));
    }
    for (int lane = 0; lane < 2; lane += 1) {
        out.push_back(formatLane(eng, eng.race, lane));
    }
    return out;
}
