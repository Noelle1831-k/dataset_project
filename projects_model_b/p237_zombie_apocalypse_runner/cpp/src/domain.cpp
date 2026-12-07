#include "common.hpp"

namespace engine {

const std::vector<std::string> &classes() {
    static const std::vector<std::string> values = {"TRACEUR", "GUNNER", "MEDIC", "SCAV"};
    return values;
}

const std::vector<std::string> &statuses() {
    static const std::vector<std::string> values = {"ACTIVE", "DOWNED", "EXTRACTED"};
    return values;
}

const ClassProfile &profile_of(const std::string &archetype) {
    static const std::map<std::string, ClassProfile> profiles = {
        {"TRACEUR", {2, 3, 0, 0}},
        {"GUNNER", {0, 1, 3, 0}},
        {"MEDIC", {1, 2, 1, 0}},
        {"SCAV", {1, 2, 0, 2}},
    };
    static const ClassProfile fallback = {1, 2, 0, 0};
    auto it = profiles.find(archetype);
    if (it == profiles.end()) {
        return fallback;
    }
    return it->second;
}

i64 score_of(const Runner &runner) {
    i64 total = runner.distance * 2 + runner.kills * 25 + runner.supplies * 3 + runner.health;
    if (runner.status == "EXTRACTED") {
        total += 300;
    } else if (runner.status == "DOWNED") {
        total /= 2;
    }
    return total;
}

void refresh_runner(Runner &runner) {
    if (runner.health <= 0) {
        runner.health = 0;
        runner.stamina = 0;
        runner.status = "DOWNED";
    } else if (runner.distance >= SAFE_DISTANCE) {
        runner.status = "EXTRACTED";
    } else {
        runner.status = "ACTIVE";
    }
    runner.score = score_of(runner);
}

Runner build_runner(const std::string &rid, const std::string &archetype, i64 pace, i64 health) {
    const ClassProfile &profile = profile_of(archetype);
    Runner runner;
    runner.rid = rid;
    runner.archetype = archetype;
    runner.pace = pace;
    runner.health = health;
    runner.stamina = std::min<i64>(STAMINA_CAP, 24 + pace * 2);
    runner.supplies = 4 + profile.supply;
    runner.distance = 0;
    runner.kills = 0;
    refresh_runner(runner);
    return runner;
}

Runner clone_runner(const Runner &runner) {
    return runner;
}

bool is_active(const Runner &runner) {
    return runner.status == "ACTIVE";
}

}  // namespace engine
