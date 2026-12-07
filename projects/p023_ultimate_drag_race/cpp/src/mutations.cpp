#include "app.hpp"

std::vector<std::string> doInit(Engine &eng, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    int trackLen = 0;
    if (!parseRange(args[0], 10, 100000, trackLen)) {
        return {"ERR ARG"};
    }
    eng.trackLen = trackLen;
    eng.cars.clear();
    eng.hasRace = false;
    eng.race = Race();
    eng.racesDone = 0;
    return {"OK INIT " + std::to_string(trackLen)};
}

std::vector<std::string> doCar(Engine &eng, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return {"ERR SYNTAX"};
    }
    if (!isValidId(args[0])) {
        return {"ERR ARG"};
    }
    int accel = 0;
    int topSpeed = 0;
    int nitro = 0;
    if (!parseRange(args[1], 1, 300, accel)) {
        return {"ERR ARG"};
    }
    if (!parseRange(args[2], 1, 2000, topSpeed)) {
        return {"ERR ARG"};
    }
    if (!parseRange(args[3], 0, MAX_NITRO, nitro)) {
        return {"ERR ARG"};
    }
    if (eng.trackLen <= 0) {
        return {"ERR NO_INIT"};
    }
    if (accel > topSpeed) {
        return {"ERR DOMAIN"};
    }
    if (findCar(eng, args[0]) >= 0) {
        return {"ERR DUP_CAR"};
    }
    if (static_cast<int>(eng.cars.size()) >= MAX_CARS) {
        return {"ERR FULL"};
    }
    eng.cars.push_back(makeCar(args[0], accel, topSpeed, nitro));
    return {"OK CAR " + args[0] + " " + std::to_string(accel) + " " +
            std::to_string(topSpeed) + " " + std::to_string(nitro)};
}

std::vector<std::string> doRace(Engine &eng, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return {"ERR SYNTAX"};
    }
    if (!isValidId(args[0]) || !isValidId(args[1])) {
        return {"ERR ARG"};
    }
    if (eng.trackLen <= 0) {
        return {"ERR NO_INIT"};
    }
    if (args[0] == args[1]) {
        return {"ERR DOMAIN"};
    }
    if (eng.hasRace && eng.race.active) {
        return {"ERR RACE_ACTIVE"};
    }
    int ia = findCar(eng, args[0]);
    int ib = findCar(eng, args[1]);
    if (ia < 0 || ib < 0) {
        return {"ERR NO_CAR"};
    }
    eng.race = makeRace(ia, ib, args[0], args[1]);
    eng.hasRace = true;
    return {"OK RACE " + args[0] + " " + args[1]};
}

std::vector<std::string> doNitro(Engine &eng, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    if (!isValidId(args[0])) {
        return {"ERR ARG"};
    }
    if (!eng.hasRace || !eng.race.active) {
        return {"ERR NO_RACE"};
    }
    int index = findCar(eng, args[0]);
    if (index < 0) {
        return {"ERR NO_CAR"};
    }
    if (index != eng.race.ia && index != eng.race.ib) {
        return {"ERR NOT_RACING"};
    }
    Car *car = getCar(eng, args[0]);
    if (car->nitro <= 0) {
        return {"ERR NO_NITRO"};
    }
    bool isLaneA = index == eng.race.ia;
    if (isLaneA && eng.race.boostA > 0) {
        return {"ERR NITRO_ACTIVE"};
    }
    if (!isLaneA && eng.race.boostB > 0) {
        return {"ERR NITRO_ACTIVE"};
    }
    if (isLaneA) {
        eng.race.boostA = BOOST_TICKS;
    } else {
        eng.race.boostB = BOOST_TICKS;
    }
    car->nitro -= 1;
    return {"OK NITRO " + args[0] + " " + std::to_string(car->nitro)};
}

void applyTick(Engine &eng, Race &race) {
    Car &carA = eng.cars[static_cast<std::size_t>(race.ia)];
    int accelA = carA.accel;
    if (race.boostA > 0) {
        accelA = accelA * 2;
        race.boostA -= 1;
    }
    int speedA = race.spdA + accelA;
    if (speedA > carA.topSpeed) {
        speedA = carA.topSpeed;
    }
    race.spdA = speedA;
    race.posA += speedA;
    Car &carB = eng.cars[static_cast<std::size_t>(race.ib)];
    int accelB = carB.accel;
    if (race.boostB > 0) {
        accelB = accelB * 2;
        race.boostB -= 1;
    }
    int speedB = race.spdB + accelB;
    if (speedB > carB.topSpeed) {
        speedB = carB.topSpeed;
    }
    race.spdB = speedB;
    race.posB += speedB;
    race.ticks += 1;
}

std::string resolveFinish(Engine &eng, Race &race) {
    bool crossedA = race.posA >= eng.trackLen;
    bool crossedB = race.posB >= eng.trackLen;
    if (!crossedA && !crossedB) {
        return "";
    }
    int winnerLane = 0;
    if (crossedA && crossedB) {
        if (race.posB > race.posA) {
            winnerLane = 1;
        } else if (race.posA == race.posB && race.b < race.a) {
            winnerLane = 1;
        }
    } else if (crossedB) {
        winnerLane = 1;
    }
    race.active = false;
    race.time = race.ticks;
    std::string winner = winnerLane == 0 ? race.a : race.b;
    race.winner = winner;
    eng.cars[static_cast<std::size_t>(race.ia)].races += 1;
    eng.cars[static_cast<std::size_t>(race.ib)].races += 1;
    Car &winnerCar = winnerLane == 0 ? eng.cars[static_cast<std::size_t>(race.ia)]
                                     : eng.cars[static_cast<std::size_t>(race.ib)];
    winnerCar.wins += 1;
    if (winnerCar.best == 0 || race.time < winnerCar.best) {
        winnerCar.best = race.time;
    }
    if (winnerCar.nitro < MAX_NITRO) {
        winnerCar.nitro += 1;
    }
    eng.racesDone += 1;
    return winner;
}

std::vector<std::string> doStep(Engine &eng, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    int ticks = 0;
    if (!parseRange(args[0], 1, 5000, ticks)) {
        return {"ERR ARG"};
    }
    if (!eng.hasRace || !eng.race.active) {
        return {"ERR NO_RACE"};
    }
    int applied = 0;
    std::string winner;
    while (applied < ticks) {
        if (!eng.race.active) {
            break;
        }
        applyTick(eng, eng.race);
        applied += 1;
        winner = resolveFinish(eng, eng.race);
    }
    std::vector<std::string> out;
    out.push_back("OK STEP " + std::to_string(applied));
    if (!winner.empty()) {
        out.push_back("FINISH " + winner + " " + std::to_string(eng.race.time));
    }
    return out;
}
