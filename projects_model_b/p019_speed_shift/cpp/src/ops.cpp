#include "common.hpp"

using namespace std;
using namespace engine;

std::vector<std::string> engine::opRegister(Registry &reg, const std::vector<std::string> &tokens) {
    if (tokens.size() != 5) {
        return errLine(ErrCode::BadSyntax);
    }
    const string &carId = tokens[1];
    if (!isValidId(carId)) {
        return errLine(ErrCode::BadArg);
    }
    i64 top = 0;
    i64 accel = 0;
    i64 grip = 0;
    if (!decodeBounded(tokens[2], kTopMin, kTopMax, top) ||
        !decodeBounded(tokens[3], kAccMin, kAccMax, accel) ||
        !decodeBounded(tokens[4], kGripMin, kGripMax, grip)) {
        return errLine(ErrCode::BadArg);
    }
    if (!reg.addCar(buildCar(carId, top, accel, grip))) {
        return errLine(ErrCode::DupId);
    }
    return {"OK CAR " + carId + " " + to_string(top) + " " + to_string(accel) + " " + to_string(grip)};
}

std::vector<std::string> engine::opRace(Registry &reg, const std::vector<std::string> &tokens) {
    if (tokens.size() != 5) {
        return errLine(ErrCode::BadSyntax);
    }
    const string &raceId = tokens[1];
    if (!isValidId(raceId)) {
        return errLine(ErrCode::BadArg);
    }
    i64 laps = 0;
    i64 track = 0;
    vector<string> roster;
    if (!decodeBounded(tokens[2], kLapsMin, kLapsMax, laps) ||
        !decodeBounded(tokens[3], kTrackMin, kTrackMax, track) ||
        !splitCsv(tokens[4], roster)) {
        return errLine(ErrCode::BadArg);
    }
    Race race;
    race.id = raceId;
    race.laps = laps;
    race.track = track;
    for (const string &carId : roster) {
        if (!isValidId(carId) || !reg.hasCar(carId)) {
            return errLine(ErrCode::BadArg);
        }
        if (race.entrants.find(carId) != race.entrants.end()) {
            return errLine(ErrCode::BadArg);
        }
        const Car *car = reg.getCar(carId);
        race.entrants.emplace(carId, buildEntrant(*car));
        race.order.push_back(carId);
    }
    if (!reg.addRace(race)) {
        return errLine(ErrCode::DupId);
    }
    return {"OK RACE " + raceId + " " + to_string(laps) + " " + to_string(track) + " " +
            to_string(race.entrants.size())};
}

std::vector<std::string> engine::opShift(Registry &reg, Journal &jrn, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return errLine(ErrCode::BadSyntax);
    }
    Race *race = reg.getRace(tokens[1]);
    if (race == nullptr) {
        return errLine(ErrCode::NotFound);
    }
    const string &carId = tokens[2];
    if (!isValidId(carId)) {
        return errLine(ErrCode::BadArg);
    }
    i64 gear = 0;
    if (!decodeInt(tokens[3], gear) || gear < kGearMin || gear > kGearMax) {
        return errLine(ErrCode::BadGear);
    }
    Entrant *row = reg.entrant(*race, carId);
    if (row == nullptr) {
        return errLine(ErrCode::NotFound);
    }
    if (row->finished) {
        return errLine(ErrCode::RaceOver);
    }
    jrn.record(race->id, carId, race->tick, race->entrants);
    Advance next = advance(*row, gear);
    row->speed = next.speed;
    row->dist = next.dist;
    row->gear = next.gear;
    race->tick += 1;
    row->tick = race->tick;
    i64 laps = lapsFor(next.dist, race->track);
    row->laps = laps < race->laps ? laps : race->laps;
    if (laps >= race->laps) {
        row->finished = true;
    }
    return {"TICK " + to_string(race->tick) + " " + carId + " " + to_string(next.speed) + " " +
            to_string(next.gear) + " " + to_string(next.dist)};
}

std::vector<std::string> engine::opRollback(Registry &reg, Journal &jrn, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return errLine(ErrCode::BadSyntax);
    }
    Race *race = reg.getRace(tokens[1]);
    if (race == nullptr) {
        return errLine(ErrCode::NotFound);
    }
    JournalEntry entry;
    if (!jrn.rewind(race->id, entry)) {
        return errLine(ErrCode::NoHistory);
    }
    race->entrants = entry.entrants;
    race->tick = entry.tick;
    return {"ROLLBACK " + race->id + " " + to_string(entry.tick) + " " + entry.car};
}
