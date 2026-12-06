#include "app.hpp"

static const int MAX_FIELD = 8;

bool car_build(const std::vector<std::string> &tok, Car &out, std::string &err) {
    if (tok.size() != 6) {
        err = "ARG";
        return false;
    }
    ll speed = 0;
    ll accel = 0;
    ll handling = 0;
    ll mass = 0;
    if (!int_parse(tok[1], speed) || !int_parse(tok[2], accel) ||
        !int_parse(tok[3], handling) || !int_parse(tok[4], mass)) {
        err = "ARG";
        return false;
    }
    if (speed < 0 || speed > 400 || accel < 0 || accel > 100 ||
        handling < 0 || handling > 100 || mass < 100 || mass > 2000) {
        err = "RANGE";
        return false;
    }
    out.cid = tok[0];
    out.speed = static_cast<int>(speed);
    out.accel = static_cast<int>(accel);
    out.handling = static_cast<int>(handling);
    out.mass = static_cast<int>(mass);
    out.owner = tok[5];
    return true;
}

bool track_build(const std::vector<std::string> &tok, Track &out, std::string &err) {
    if (tok.size() != 4) {
        err = "ARG";
        return false;
    }
    ll length = 0;
    ll grip = 0;
    ll corners = 0;
    if (!int_parse(tok[1], length) || !int_parse(tok[2], grip) ||
        !int_parse(tok[3], corners)) {
        err = "ARG";
        return false;
    }
    if (length < 1 || length > 100000 || grip < 0 || grip > 100 ||
        corners < 0 || corners > 200) {
        err = "RANGE";
        return false;
    }
    out.tid = tok[0];
    out.length = static_cast<int>(length);
    out.grip = static_cast<int>(grip);
    out.corners = static_cast<int>(corners);
    return true;
}

bool race_build(const Store &store, const std::vector<std::string> &tok,
                Race &out, std::string &err) {
    if (tok.size() < 4) {
        err = "ARG";
        return false;
    }
    ll count = 0;
    if (!int_parse(tok[2], count)) {
        err = "ARG";
        return false;
    }
    if (count < 1 || count > MAX_FIELD) {
        err = "RANGE";
        return false;
    }
    std::size_t field = tok.size() - 3;
    if (static_cast<ll>(field) != count) {
        err = "ARG";
        return false;
    }
    if (store.tracks.find(tok[1]) == store.tracks.end()) {
        err = "NOENT";
        return false;
    }
    std::map<std::string, bool> seen;
    for (std::size_t i = 3; i < tok.size(); i += 1) {
        if (seen.find(tok[i]) != seen.end()) {
            err = "DUP";
            return false;
        }
        seen[tok[i]] = true;
        if (store.cars.find(tok[i]) == store.cars.end()) {
            err = "NOENT";
            return false;
        }
    }
    out.rid = tok[0];
    out.track = tok[1];
    out.tick = 0;
    out.cars.clear();
    for (std::size_t i = 3; i < tok.size(); i += 1) {
        RaceCar rc;
        rc.cid = tok[i];
        rc.progress = 0;
        rc.damage = 0;
        rc.finished = false;
        out.cars.push_back(rc);
    }
    return true;
}

ll effective_speed(const Car &car, const Track &track, int damage) {
    ll eff = car.speed + car.accel * 3 + car.handling / 4;
    eff -= track.corners * (100 - car.handling) / 20;
    eff -= damage * 4;
    if (eff < 0) {
        eff = 0;
    }
    eff += eff * track.grip / 20000;
    if (eff < 0) {
        eff = 0;
    }
    return eff;
}

int damage_gain(const Car &car, const Track &track, ll eff) {
    int raw = track.corners * (300 - car.handling) / 400 - 1;
    int gain = raw > 0 ? raw : 0;
    if (eff > 320) {
        gain += 2;
    }
    return gain;
}

RaceCar *advance_race(const Store &store, Race &race, int steps) {
    for (int s = 0; s < steps; s += 1) {
        race.tick += 1;
        for (std::size_t i = 0; i < race.cars.size(); i += 1) {
            RaceCar &rc = race.cars[i];
            if (rc.finished) {
                continue;
            }
            const Car &car = store.cars.at(rc.cid);
            const Track &track = store.tracks.at(race.track);
            ll eff = effective_speed(car, track, rc.damage);
            rc.progress += eff;
            if (rc.progress >= track.length) {
                rc.progress = track.length;
                rc.finished = true;
            }
            rc.damage += damage_gain(car, track, eff);
            if (rc.damage > 100) {
                rc.damage = 100;
            }
        }
    }
    return leader_ptr(race);
}

RaceCar *leader_ptr(Race &race) {
    RaceCar *best = NULL;
    for (std::size_t i = 0; i < race.cars.size(); i += 1) {
        RaceCar &rc = race.cars[i];
        if (best == NULL) {
            best = &rc;
            continue;
        }
        if (rc.progress > best->progress) {
            best = &rc;
        } else if (rc.progress == best->progress && rc.cid < best->cid) {
            best = &rc;
        }
    }
    return best;
}
