#include "common.hpp"

#include <algorithm>
#include <sstream>
#include <stdexcept>

using namespace std;

namespace engine {

string Engine::initialize(const LexLine &line) {
    lex_ensure_keys(line, {"difficulty", "wind", "visibility", "ammo", "seed"});
    const i64 difficulty = lex_optional_int(line, "difficulty", 1, 5, 2);
    const i64 wind = lex_optional_int(line, "wind", -50, 50, 0);
    const i64 visibility = lex_optional_int(line, "visibility", 1, 100, 80);
    const i64 ammo = lex_optional_int(line, "ammo", 1, 100, 30);
    const i64 seed = lex_optional_int(line, "seed", 0, 999999, 0);
    mission = domain_make_mission();
    mission.initialized = true;
    mission.difficulty = difficulty;
    mission.wind = wind;
    mission.visibility = visibility;
    mission.ammo = ammo;
    mission.seed = seed;
    registry.clear();
    journal.clear();
    ostringstream output;
    output << "MISSION difficulty=" << difficulty << " wind=" << wind
           << " visibility=" << visibility << " ammo=" << ammo
           << " seed=" << seed << " targets=0 status=ACTIVE";
    return output.str();
}

string Engine::add_target(const LexLine &line) {
    lex_ensure_keys(line, {"id", "distance", "threat", "priority", "armor"});
    const string ident = lex_require_text(line, "id", 15);
    if (!domain_valid_ident(ident)) {
        throw runtime_error("BAD_ARG");
    }
    const i64 distance = lex_require_int(line, "distance", 100, 2500);
    const i64 threat = lex_require_int(line, "threat", 0, 100);
    const i64 priority = lex_require_int(line, "priority", 1, 5);
    const i64 armor = lex_optional_int(line, "armor", 0, 20, 1);
    if (!mission.initialized) {
        throw runtime_error("NO_MISSION");
    }
    if (mission.state != MissionState::Active) {
        throw runtime_error("MISSION_END");
    }
    if (registry.find(ident) != nullptr) {
        throw runtime_error("DUPLICATE");
    }
    if (registry.total() >= 128) {
        throw runtime_error("FULL");
    }
    Target target = domain_build_target(ident, distance, threat, priority, armor);
    journal.record("TARGET", mission, registry);
    registry.add(target);
    ostringstream output;
    output << "TARGET id=" << ident << " distance=" << distance
           << " threat=" << threat << " priority=" << priority
           << " armor=" << armor << " hp=" << target.hp << " status=ACTIVE";
    return output.str();
}

string Engine::engage(const LexLine &line) {
    lex_ensure_keys(line, {"id", "aim"});
    const string ident = lex_require_text(line, "id", 15);
    const i64 aim = lex_require_int(line, "aim", 0, 100);
    if (!mission.initialized) {
        throw runtime_error("NO_MISSION");
    }
    if (mission.state != MissionState::Active) {
        throw runtime_error("MISSION_END");
    }
    Target &target = registry.require(ident);
    if (!target.active()) {
        throw runtime_error("TARGET_DOWN");
    }
    if (mission.ammo <= 0) {
        throw runtime_error("NO_AMMO");
    }
    const i64 accuracy = compute_accuracy(target, aim);
    const i64 roll = compute_dispersion(target);
    const bool hit = roll < accuracy;
    const int head = (hit && roll * 5 < accuracy) ? 1 : 0;
    journal.record("ENGAGE", mission, registry);
    i64 damage = 0;
    if (hit) {
        damage = 15 + accuracy / 150 + target.priority * 2;
        if (head == 1) {
            damage += 40;
        }
        target.hp = max<i64>(0, target.hp - damage);
        ++mission.hits;
        if (target.hp == 0) {
            target.state = TargetState::Eliminated;
            ++mission.kills;
            registry.mark_eliminated();
            const bool one_shot = target.shots == 0;
            i64 reward = target.priority * 150 + target.threat * 5;
            reward += max<i64>(0, 2000 - target.distance) / 10;
            reward += one_shot ? 100 : 0;
            mission.score += reward;
            if (registry.active_count() == 0) {
                mission.score += 500;
                mission.state = MissionState::Completed;
            }
        }
    } else {
        ++mission.misses;
        const i64 gain = 6 + target.threat / 10 + mission.difficulty * 3;
        mission.exposure = min<i64>(100, mission.exposure + gain);
        if (mission.exposure >= 100) {
            mission.state = MissionState::Failed;
        }
    }
    ++target.shots;
    target.best = max(target.best, accuracy);
    ++mission.shots;
    --mission.ammo;
    ostringstream output;
    output << "SHOT id=" << ident << " hit=" << (hit ? 1 : 0)
           << " head=" << head << " damage=" << damage
           << " hp=" << target.hp << " status=" << domain_target_label(target.state)
           << " ammo=" << mission.ammo << " accuracy=" << accuracy
           << " roll=" << roll << " exposure=" << mission.exposure
           << " score=" << mission.score
           << " mission=" << domain_mission_label(mission.state);
    return output.str();
}

i64 Engine::compute_accuracy(const Target &target, i64 aim) const {
    i64 value = 6000 + aim * 35;
    value -= max<i64>(0, target.distance - 300) * 2;
    value -= abs(mission.wind) * 40;
    value -= (100 - mission.visibility) * 20;
    value -= mission.difficulty * 100;
    return max<i64>(50, min<i64>(9900, value));
}

i64 Engine::compute_dispersion(const Target &target) const {
    i64 value = mission.seed * 1103515245;
    value += mission.shots * 12345;
    value += domain_ident_checksum(target.ident) * 7919;
    value += 65537;
    return value % 10000;
}

string Engine::undo(const LexLine &line) {
    lex_require_no_args(line);
    Snapshot snapshot = journal.undo();
    mission = snapshot.mission;
    registry.restore(snapshot.items, snapshot.added, snapshot.eliminated);
    ostringstream output;
    output << "UNDO action=" << snapshot.label << " ammo=" << mission.ammo
           << " score=" << mission.score << " targets=" << registry.total()
           << " status=" << domain_mission_label(mission.state);
    return output.str();
}

string Engine::report() const {
    if (!mission.initialized) {
        throw runtime_error("NO_MISSION");
    }
    i64 accuracy = 0;
    if (mission.shots > 0) {
        accuracy = mission.hits * 10000 / mission.shots;
    }
    ostringstream output;
    output << "REPORT status=" << domain_mission_label(mission.state)
           << " score=" << mission.score << " kills=" << mission.kills
           << " shots=" << mission.shots << " hits=" << mission.hits
           << " misses=" << mission.misses << " ammo=" << mission.ammo
           << " exposure=" << mission.exposure
           << " active=" << registry.active_count()
           << " total=" << registry.total() << " accuracy=" << accuracy;
    return output.str();
}

}  // namespace engine
