#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 vehicle_pace(const string& vehicle) {
    if (vehicle == "bolt") {
        return 25;
    }
    if (vehicle == "comet") {
        return 23;
    }
    return 21;
}

i64 track_modifier(const string& track) {
    if (track == "city") {
        return 4;
    }
    if (track == "desert") {
        return 0;
    }
    return -3;
}

}  // namespace

namespace engine {

Racer make_racer(const string& racer_id,
                 const string& track,
                 const string& vehicle,
                 i64 skill,
                 i64 fuel,
                 i64 boost) {
    Racer racer;
    racer.racer_id = racer_id;
    racer.track = track;
    racer.vehicle = vehicle;
    racer.skill = skill;
    racer.fuel = fuel;
    racer.boost = boost;
    if (!invariant(racer)) {
        throw ProtocolError(Status::BadArg);
    }
    return racer;
}

bool invariant(const Racer& racer) {
    bool known_track = racer.track == "city" || racer.track == "desert" ||
                       racer.track == "alpine";
    bool known_vehicle = racer.vehicle == "bolt" || racer.vehicle == "comet" ||
                         racer.vehicle == "titan";
    bool known_status = racer.status == "active" || racer.status == "finished";
    return known_track && known_vehicle && known_status && racer.skill >= 0 &&
           racer.skill <= 100 && racer.fuel >= 0 && racer.fuel <= 1000 &&
           racer.boost >= 0 && racer.boost <= 20 && racer.progress >= 0 &&
           racer.progress <= 10000;
}

bool is_active(const Racer& racer) {
    return racer.status == "active";
}

i64 tick_power(Racer& racer) {
    i64 pace = vehicle_pace(racer.vehicle) + track_modifier(racer.track);
    pace += racer.skill / 10;
    if (racer.fuel >= 5) {
        racer.fuel -= 5;
    } else {
        racer.fuel = 0;
        pace = pace / 2;
        if (pace < 1) {
            pace = 1;
        }
    }
    if (racer.boost > 0 && racer.fuel >= 10) {
        pace += 15;
        racer.fuel -= 10;
        racer.boost -= 1;
    }
    return pace;
}

void advance_one(Racer& racer, i64 tick) {
    if (!is_active(racer)) {
        return;
    }
    racer.elapsed += 1;
    racer.progress = min<i64>(10000, racer.progress + tick_power(racer));
    if (racer.progress >= 10000) {
        racer.progress = 10000;
        racer.status = "finished";
        racer.finish_tick = tick;
    }
}

string racer_line(const Racer& racer) {
    ostringstream output;
    output << "id=" << racer.racer_id << " progress=" << racer.progress
           << " status=" << racer.status << " track=" << racer.track
           << " vehicle=" << racer.vehicle;
    return output.str();
}

}  // namespace engine
