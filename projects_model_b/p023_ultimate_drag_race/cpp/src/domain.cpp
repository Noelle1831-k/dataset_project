#include "common.hpp"

using namespace std;
using namespace engine;

string engine::classify(i64 accel, i64 top, i64 grip) {
    if (accel >= 80 && top >= 300) {
        return "TOP_FUEL";
    }
    if (grip >= 80) {
        return "GRIP";
    }
    return "STREET";
}

i64 engine::scoreFor(i64 track, i64 ticks) {
    if (ticks <= 0) {
        return 0;
    }
    return track * 10000 / ticks;
}

pair<i64, i64> engine::simulate(const Racer& racer, i64 track) {
    i64 step = racer.accel + racer.grip / 4;
    i64 cap = racer.top + 40;
    i64 boost = racer.nitro * 30;
    i64 speed = 0;
    i64 distance = 0;
    i64 ticks = 0;
    while (distance < track && ticks < TICK_LIMIT) {
        ticks += 1;
        speed = min(cap + boost, speed + step);
        distance += speed;
    }
    return pair<i64, i64>(ticks, distance);
}

pair<i64, i64> engine::registerRun(Racer& racer, i64 track) {
    pair<i64, i64> result = simulate(racer, track);
    i64 ticks = result.first;
    i64 score = scoreFor(track, ticks);
    racer.runs.push_back(ticks);
    if (static_cast<i64>(racer.runs.size()) > MAX_RUNS) {
        racer.runs.erase(racer.runs.begin());
    }
    racer.totalRuns += 1;
    if (racer.best < 0 || ticks < racer.best) {
        racer.best = ticks;
        racer.bestScore = score;
    }
    return pair<i64, i64>(ticks, score);
}

Outcome engine::fail(const string& code) {
    Outcome result;
    result.ok = false;
    result.lines.push_back("ERR " + code);
    return result;
}

Outcome engine::accept(const vector<string>& lines) {
    Outcome result;
    result.ok = true;
    result.lines = lines;
    return result;
}
