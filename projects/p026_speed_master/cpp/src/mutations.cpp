#include "app.hpp"

namespace sm {

long long lapTimeMs(const Track &track, const Car &car, bool boosted) {
    long long segBase = track.lengthM / track.corners;
    long long remainder = track.lengthM % track.corners;
    long long total = 0;
    for (long long index = 0; index < track.corners; index += 1) {
        long long segLen = segBase;
        if (index == track.corners - 1) {
            segLen += remainder;
        }
        long long resistance = (index * 37 + track.corners * 11) % 100 + 20;
        long long speed = car.top * (240 - resistance) / 240;
        speed += car.accel / 4;
        speed += car.grip * 3 / 10;
        if (boosted) {
            speed = speed * 5 / 4;
        }
        if (speed < 1) {
            speed = 1;
        }
        total += segLen * 3600 / speed;
    }
    return total;
}

std::vector<std::string> cmdCar(Store &store, UndoStack &stack,
                                const std::vector<std::string> &tokens) {
    std::vector<std::string> reply;
    if (tokens.size() != 6) {
        reply.push_back("ERR ARGS");
        return reply;
    }
    std::string cid;
    std::string err;
    if (!parseIdArg(tokens, 1, cid, err)) {
        reply.push_back(err);
        return reply;
    }
    long long top = 0;
    long long accel = 0;
    long long grip = 0;
    long long boosts = 0;
    if (!parseIntArg(tokens, 2, 50, 500, top, err)) {
        reply.push_back(err);
        return reply;
    }
    if (!parseIntArg(tokens, 3, 10, 200, accel, err)) {
        reply.push_back(err);
        return reply;
    }
    if (!parseIntArg(tokens, 4, 10, 200, grip, err)) {
        reply.push_back(err);
        return reply;
    }
    if (!parseIntArg(tokens, 5, 0, 10, boosts, err)) {
        reply.push_back(err);
        return reply;
    }
    Car car(cid, top, accel, grip, boosts);
    std::string status = store.addCar(car);
    if (!status.empty()) {
        reply.push_back(status);
        return reply;
    }
    stack.record(Action("CAR", cid, ""));
    reply.push_back("OK CAR " + cid);
    return reply;
}

std::vector<std::string> cmdTrack(Store &store, UndoStack &stack,
                                  const std::vector<std::string> &tokens) {
    std::vector<std::string> reply;
    if (tokens.size() != 4) {
        reply.push_back("ERR ARGS");
        return reply;
    }
    std::string tid;
    std::string err;
    if (!parseIdArg(tokens, 1, tid, err)) {
        reply.push_back(err);
        return reply;
    }
    long long lengthM = 0;
    long long corners = 0;
    if (!parseIntArg(tokens, 2, 100, 10000, lengthM, err)) {
        reply.push_back(err);
        return reply;
    }
    if (!parseIntArg(tokens, 3, 1, 20, corners, err)) {
        reply.push_back(err);
        return reply;
    }
    Track track(tid, lengthM, corners);
    std::string status = store.addTrack(track);
    if (!status.empty()) {
        reply.push_back(status);
        return reply;
    }
    stack.record(Action("TRACK", tid, ""));
    reply.push_back("OK TRACK " + tid);
    return reply;
}

std::vector<std::string> cmdRun(Store &store, UndoStack &stack,
                                const std::vector<std::string> &tokens) {
    std::vector<std::string> reply;
    if (tokens.size() != 4) {
        reply.push_back("ERR ARGS");
        return reply;
    }
    std::string cid;
    std::string tid;
    std::string err;
    if (!parseIdArg(tokens, 1, cid, err)) {
        reply.push_back(err);
        return reply;
    }
    if (!parseIdArg(tokens, 2, tid, err)) {
        reply.push_back(err);
        return reply;
    }
    Car *car = store.findCar(cid);
    if (car == NULL) {
        reply.push_back("ERR NO_CAR");
        return reply;
    }
    Track *track = store.findTrack(tid);
    if (track == NULL) {
        reply.push_back("ERR NO_TRACK");
        return reply;
    }
    long long boost = 0;
    if (!parseIntArg(tokens, 3, 0, 1, boost, err)) {
        reply.push_back(err);
        return reply;
    }
    if (boost == 1 && car->boosts <= 0) {
        reply.push_back("ERR NO_BOOST");
        return reply;
    }
    long long prevBest = car->bestMs;
    bool boosted = boost == 1;
    if (boosted) {
        car->boosts -= 1;
    }
    long long elapsed = lapTimeMs(*track, *car, boosted);
    Lap lap(cid, tid, elapsed, boosted);
    std::string status = store.addLap(lap);
    if (!status.empty()) {
        if (boosted) {
            car->boosts += 1;
        }
        reply.push_back(status);
        return reply;
    }
    car->laps += 1;
    if (car->bestMs < 0 || elapsed < car->bestMs) {
        car->bestMs = elapsed;
    }
    stack.record(Action("RUN", cid, tid, prevBest, boosted));
    reply.push_back("LAP " + cid + " " + tid + " " + std::to_string(elapsed) +
                    " " + std::to_string(car->boosts));
    return reply;
}

}  // namespace sm
