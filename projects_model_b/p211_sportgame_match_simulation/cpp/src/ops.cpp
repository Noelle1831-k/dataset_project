#include "common.hpp"

using namespace std;

namespace engine {

i64 seeded_roll(i64 seed, i64 tick, int side, int kind) {
    i64 base = llabs(seed) * 1103515245LL;
    return (base + tick * 12345LL + side * 7 + kind * 13) % 1000;
}

i64 shot_chance(const Match& match, int side) {
    i64 venue_bonus = 0;
    if (match.venue == "HOME" && side == 0) {
        venue_bonus = 30;
    }
    if (match.venue == "AWAY" && side == 1) {
        venue_bonus = 30;
    }
    i64 weather_bonus = 0;
    if (match.weather == "CLEAR") {
        weather_bonus = 60;
    } else if (match.weather == "RAIN") {
        weather_bonus = -40;
    } else {
        weather_bonus = -20;
    }
    return 180 + weather_bonus + venue_bonus;
}

OperationEngine::OperationEngine(Journal& journal) : journal_(journal) {}

string OperationEngine::shot(Match& match, int side, i64 roll) {
    SideStats& stats = match.stats[side];
    i64 chance = shot_chance(match, side);
    stats.shots += 1;
    if (roll < chance) {
        stats.goals += 1;
        stats.ontarget += 1;
        match.score[side] += 1;
        return "GOAL";
    }
    if (roll < chance + 250) {
        stats.ontarget += 1;
        return "SAVED";
    }
    return "OFF";
}

string OperationEngine::pass(Match& match, int side, i64 roll) {
    SideStats& stats = match.stats[side];
    stats.passes += 1;
    i64 threshold = 700 + (match.weather == "CLEAR" ? 40
                         : match.weather == "RAIN" ? -90 : -60);
    if (roll < threshold) {
        stats.completed += 1;
        return "COMPLETE";
    }
    return "INTERCEPTED";
}

string OperationEngine::press(Match& match, int side, i64 roll) {
    SideStats& stats = match.stats[side];
    stats.presses += 1;
    if (roll < 421) {
        stats.turnovers += 1;
        return "TAKEN";
    }
    return "BEATEN";
}

string OperationEngine::foul(Match& match, int side, i64 roll) {
    SideStats& stats = match.stats[side];
    stats.fouls += 1;
    if (roll < 81) {
        stats.red += 1;
        return "RED";
    }
    if (roll < 301) {
        stats.yellow += 1;
        return "YELLOW";
    }
    return "PLAYON";
}

string OperationEngine::resolve(Match& match, int side, int kind) {
    journal_.push(match.mid, make_snapshot(match));
    match.tick += 1;
    i64 roll = seeded_roll(match.seed, match.tick, side, kind);
    string result;
    if (kind == 0) {
        result = shot(match, side, roll);
    } else if (kind == 1) {
        result = pass(match, side, roll);
    } else if (kind == 2) {
        result = press(match, side, roll);
    } else {
        result = foul(match, side, roll);
    }
    match.events.push_back(to_string(match.tick) + ":" + side_name(side) +
                           ":" + result);
    return result;
}

size_t OperationEngine::undo(Match& match, size_t count) {
    return journal_.rollback(match, count);
}

}  // namespace engine
