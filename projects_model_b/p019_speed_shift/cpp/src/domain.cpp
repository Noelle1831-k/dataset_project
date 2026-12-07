#include "common.hpp"

using namespace std;
using namespace engine;

const char *engine::errText(ErrCode code) {
    switch (code) {
        case ErrCode::BadSyntax: return "ERR BAD_SYNTAX";
        case ErrCode::BadArg: return "ERR BAD_ARG";
        case ErrCode::BadGear: return "ERR BAD_GEAR";
        case ErrCode::DupId: return "ERR DUP_ID";
        case ErrCode::NotFound: return "ERR NOT_FOUND";
        case ErrCode::RaceOver: return "ERR RACE_OVER";
        case ErrCode::NoHistory: return "ERR NO_HISTORY";
        case ErrCode::Empty: return "ERR EMPTY";
    }
    return "ERR BAD_SYNTAX";
}

vector<string> engine::errLine(ErrCode code) {
    return vector<string>{string(errText(code))};
}

i64 engine::gearCap(i64 top, i64 gear) {
    return (top * gear) / kGearMax;
}

Car engine::buildCar(const string &id, i64 top, i64 accel, i64 grip) {
    Car car;
    car.id = id;
    car.top = top;
    car.accel = accel;
    car.grip = grip;
    return car;
}

Entrant engine::buildEntrant(const Car &car) {
    Entrant row;
    row.id = car.id;
    row.top = car.top;
    row.accel = car.accel;
    row.grip = car.grip;
    return row;
}

i64 engine::effectiveCap(const Entrant &car, i64 gear) {
    i64 cap = gearCap(car.top, gear);
    i64 loss = (cap * (100 - car.grip)) / 400;
    i64 value = cap - loss;
    return value > 0 ? value : 0;
}

Advance engine::advance(const Entrant &car, i64 gear) {
    i64 jump = gear - car.gear;
    i64 boost = car.accel * 2;
    i64 penalty = jump > 1 ? jump : 1;
    boost = boost / penalty;
    if (jump <= -2) {
        boost = 0;
    }
    i64 cap = effectiveCap(car, gear);
    i64 speed = car.speed;
    if (cap >= speed) {
        i64 target = speed + boost;
        speed = target > cap ? cap : target;
    } else {
        i64 drop = ((speed - cap) * car.grip) / 200;
        speed = speed - drop;
        if (speed < cap) {
            speed = cap;
        }
    }
    Advance result;
    result.speed = speed;
    result.dist = car.dist + (speed * 1000) / 3600;
    result.gear = gear;
    return result;
}

i64 engine::lapsFor(i64 dist, i64 track) {
    return track > 0 ? dist / track : 0;
}
