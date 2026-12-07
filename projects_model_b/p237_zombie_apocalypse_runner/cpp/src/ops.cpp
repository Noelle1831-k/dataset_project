#include "common.hpp"

namespace engine {

Engine::Engine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Status Engine::deploy(const std::string &rid, const std::string &archetype, i64 pace,
                      i64 health, std::string &line) {
    if (registry_.get(rid) != nullptr) {
        return Status::DuplicateId;
    }
    journal_.record("DEPLOY", registry_.snapshot());
    Runner runner = build_runner(rid, archetype, pace, health);
    registry_.add(runner);
    line = "DEPLOY runner=" + runner.rid + " class=" + runner.archetype +
           " pace=" + std::to_string(runner.pace) +
           " health=" + std::to_string(runner.health) +
           " score=" + std::to_string(runner.score);
    return Status::Ok;
}

void Engine::advance(Runner &runner, i64 tick_no) {
    const ClassProfile &profile = profile_of(runner.archetype);
    i64 cost = 1 + (runner.pace >= 7 ? 1 : 0);
    if (runner.stamina > 0) {
        runner.stamina = std::max<i64>(0, runner.stamina - cost);
    }
    i64 gain = runner.pace + profile.pace;
    if (runner.stamina <= 0) {
        gain = gain / 2;
    }
    runner.distance += gain;
    i64 evade = profile.evade + (runner.stamina > 0 ? 1 : 0);
    i64 pressure = runner.distance / 60 + tick_no / 3 + 1;
    if (pressure > evade) {
        runner.health -= (pressure - evade) * 2;
    }
    if (runner.archetype == "MEDIC" && tick_no % 5 == 0 && runner.health < HEALTH_CAP) {
        runner.health = std::min<i64>(HEALTH_CAP, runner.health + 3);
    }
    if (runner.archetype == "SCAV" && tick_no % 3 == 0) {
        runner.supplies = std::min<i64>(SUPPLY_CAP, runner.supplies + 2);
    }
    if (tick_no % 4 == 0) {
        runner.supplies = std::min<i64>(SUPPLY_CAP, runner.supplies + 1);
    }
    refresh_runner(runner);
}

Status Engine::tick(i64 n, std::string &line) {
    journal_.record("TICK", registry_.snapshot());
    for (i64 step = 0; step < n; ++step) {
        registry_.tick += 1;
        i64 current = registry_.tick;
        for (Runner &runner : registry_.items()) {
            if (!is_active(runner)) {
                continue;
            }
            advance(runner, current);
        }
    }
    StatusCounts counts = registry_.status_counts();
    line = "TICK tick=" + std::to_string(registry_.tick) +
           " active=" + std::to_string(static_cast<i64>(counts.active)) +
           " downed=" + std::to_string(static_cast<i64>(counts.downed)) +
           " extracted=" + std::to_string(static_cast<i64>(counts.extracted));
    return Status::Ok;
}

Status Engine::restock(const std::string &rid, i64 units, std::string &line) {
    Runner *runner = registry_.get(rid);
    if (runner == nullptr) {
        return Status::NotFound;
    }
    if (!is_active(*runner)) {
        return Status::NotActive;
    }
    journal_.record("RESTOCK", registry_.snapshot());
    runner->supplies = std::min<i64>(SUPPLY_CAP, runner->supplies + units);
    refresh_runner(*runner);
    line = "RESTOCK runner=" + runner->rid +
           " supplies=" + std::to_string(runner->supplies) +
           " score=" + std::to_string(runner->score);
    return Status::Ok;
}

Status Engine::engage(const std::string &rid, i64 zombies, std::string &line) {
    Runner *runner = registry_.get(rid);
    if (runner == nullptr) {
        return Status::NotFound;
    }
    if (!is_active(*runner)) {
        return Status::NotActive;
    }
    if (runner->supplies < 1) {
        return Status::NoSupplies;
    }
    journal_.record("ENGAGE", registry_.snapshot());
    runner->supplies -= 1;
    const ClassProfile &profile = profile_of(runner->archetype);
    i64 attack = 4 + profile.weapon + runner->pace + runner->stamina / 6;
    i64 killed = std::min<i64>(zombies, attack);
    i64 damage = (zombies - killed) * 3;
    runner->kills += killed;
    runner->health -= damage;
    refresh_runner(*runner);
    line = "ENGAGE runner=" + runner->rid +
           " kills=" + std::to_string(killed) +
           " damage=" + std::to_string(damage) +
           " health=" + std::to_string(runner->health) +
           " status=" + runner->status +
           " score=" + std::to_string(runner->score);
    return Status::Ok;
}

Status Engine::rollback(i64 steps, std::string &line) {
    if (!journal_.can_rollback(steps)) {
        return Status::RollbackRange;
    }
    Snapshot state;
    if (!journal_.rollback(steps, state)) {
        return Status::RollbackRange;
    }
    registry_.restore(state);
    line = "ROLLBACK steps=" + std::to_string(steps) +
           " tick=" + std::to_string(registry_.tick) +
           " runners=" + std::to_string(static_cast<i64>(registry_.count()));
    return Status::Ok;
}

}  // namespace engine
