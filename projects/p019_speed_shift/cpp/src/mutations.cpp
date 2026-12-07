#include "app.hpp"

namespace mutations {

void arity(const std::vector<std::string> &tokens, size_t low, size_t high) {
    if (tokens.size() < low) {
        throw parser::CliError{"BAD_ARG"};
    }
    if (tokens.size() > high) {
        throw parser::CliError{"EXTRA_ARGS"};
    }
}

std::vector<ll> splitSegments(ll length, ll count) {
    ll base = length / count;
    ll rem = length % count;
    std::vector<ll> parts;
    for (ll i = 0; i < count; i += 1) {
        if (i < rem) {
            parts.push_back(base + 1);
        } else {
            parts.push_back(base);
        }
    }
    return parts;
}

bool isCurve(ll index, ll corners) {
    if (corners <= 0) {
        return false;
    }
    return (index * 5 + corners * 3) % 11 < 4;
}

Metrics simulate(const Car &car, const Track &track, const std::vector<ll> &gears) {
    std::vector<ll> parts = splitSegments(track.length, static_cast<ll>(gears.size()));
    ll speed = car.top / 6;
    ll shifts = 0;
    ll total = 0;
    ll maxGear = gears[0];
    for (size_t i = 0; i < gears.size(); i += 1) {
        ll gear = gears[i];
        if (i > 0 && gear != gears[i - 1]) {
            shifts += 1;
        }
        if (gear > maxGear) {
            maxGear = gear;
        }
        ll target = car.top * gear / 6;
        if (target > speed) {
            speed += (target - speed) * car.accel / 100;
        } else if (target < speed) {
            speed -= (speed - target) * car.handling / 100;
        }
        if (speed < 1) {
            speed = 1;
        }
        ll segTime = parts[i] * 1000 / speed;
        if (isCurve(static_cast<ll>(i), track.corners)) {
            ll cap = car.top * (55 + car.handling) / 155;
            if (speed > cap) {
                speed = cap;
            }
            if (speed < 1) {
                speed = 1;
            }
            segTime = parts[i] * 1000 / speed;
            segTime += segTime * track.corners / 100;
        }
        total += segTime;
    }
    ll avg = car.top * 60 / 100;
    ll par = track.length * 1000 / avg;
    ll ratio = total * 10000 / par;
    ll base = 100000;
    if (ratio > 10000) {
        base = 100000 - (ratio - 10000) * 15;
        if (base < 0) {
            base = 0;
        }
    }
    ll bonus = (car.top * maxGear / 6) * car.handling / 100;
    ll score = base + bonus - shifts * 2;
    if (score < 0) {
        score = 0;
    }
    Metrics metrics;
    metrics.time = total;
    metrics.score = score;
    metrics.shifts = shifts;
    metrics.wear = shifts * 3 + track.corners * 2;
    metrics.maxGear = maxGear;
    return metrics;
}

std::vector<std::string> carCommand(Engine &engine, const std::vector<std::string> &tokens) {
    arity(tokens, 5, 5);
    std::string carId = parser::requireId(tokens[1], "BAD_ID");
    if (store::findCarIndex(engine, carId) >= 0) {
        throw parser::CliError{"DUP_CAR"};
    }
    ll top = parser::parseIntStrict(tokens[2], 30, 400, "BAD_ARG");
    ll accel = parser::parseIntStrict(tokens[3], 1, 100, "BAD_ARG");
    ll handling = parser::parseIntStrict(tokens[4], 1, 100, "BAD_ARG");
    history::record(engine, "CAR", carId);
    store::addCar(engine, carId, top, accel, handling);
    return {"OK CAR " + carId + " " + std::to_string(engine.cars.size())};
}

std::vector<std::string> trackCommand(Engine &engine, const std::vector<std::string> &tokens) {
    arity(tokens, 4, 4);
    std::string trackId = parser::requireId(tokens[1], "BAD_ID");
    if (store::findTrackIndex(engine, trackId) >= 0) {
        throw parser::CliError{"DUP_TRACK"};
    }
    ll length = parser::parseIntStrict(tokens[2], 100, 20000, "BAD_ARG");
    ll corners = parser::parseIntStrict(tokens[3], 0, 60, "BAD_ARG");
    history::record(engine, "TRACK", trackId);
    store::addTrack(engine, trackId, length, corners);
    return {"OK TRACK " + trackId + " " + std::to_string(engine.tracks.size())};
}

std::vector<std::string> runCommand(Engine &engine, const std::vector<std::string> &tokens) {
    arity(tokens, 4, 3 + 16);
    std::string carId = parser::requireId(tokens[1], "BAD_ID");
    std::string trackId = parser::requireId(tokens[2], "BAD_ID");
    int carIndex = store::findCarIndex(engine, carId);
    if (carIndex < 0) {
        throw parser::CliError{"NO_CAR"};
    }
    int trackIndex = store::findTrackIndex(engine, trackId);
    if (trackIndex < 0) {
        throw parser::CliError{"NO_TRACK"};
    }
    std::vector<std::string> gearTokens(tokens.begin() + 3, tokens.end());
    std::vector<ll> gears = parser::parseGears(gearTokens);
    if (static_cast<ll>(engine.races.size()) >= store::MAX_RACES) {
        throw parser::CliError{"CAPACITY"};
    }
    Metrics metrics = simulate(engine.cars[carIndex], engine.tracks[trackIndex], gears);
    history::record(engine, "RUN", carId);
    Race record;
    record.car = carId;
    record.track = trackId;
    record.time = metrics.time;
    record.score = metrics.score;
    record.shifts = metrics.shifts;
    record.wear = metrics.wear;
    record.distance = engine.tracks[trackIndex].length;
    record.gears = gears;
    store::addRace(engine, record);
    Car &car = engine.cars[carIndex];
    car.races += 1;
    car.wear += metrics.wear;
    car.time += metrics.time;
    if (metrics.score > car.best) {
        car.best = metrics.score;
    }
    engine.tracks[trackIndex].runs += 1;
    return {"OK RACE " + engine.races.back().id +
            " time=" + std::to_string(metrics.time) +
            " score=" + std::to_string(metrics.score) +
            " shifts=" + std::to_string(metrics.shifts) +
            " wear=" + std::to_string(metrics.wear) +
            " gear=" + std::to_string(metrics.maxGear)};
}

}  // namespace mutations
