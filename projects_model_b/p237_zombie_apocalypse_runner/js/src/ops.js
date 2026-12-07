"use strict";

const {
  CLASS_PROFILE, HEALTH_CAP, SUPPLY_CAP, createRunner, isActive, refreshRunner,
} = require("./domain");

function createEngine(registry, journal) {
  function deploy(rid, archetype, pace, health) {
    if (registry.get(rid) !== null) {
      return { ok: false, code: "DUPLICATE_ID" };
    }
    journal.record("DEPLOY", registry.snapshot());
    const runner = registry.add(createRunner(rid, archetype, pace, health));
    return {
      ok: true,
      lines: [`DEPLOY runner=${runner.rid} class=${runner.archetype} pace=${runner.pace} health=${runner.health} score=${runner.score}`],
    };
  }

  function advance(runner, tickNo) {
    const profile = CLASS_PROFILE[runner.archetype];
    const cost = 1 + (runner.pace >= 7 ? 1 : 0);
    if (runner.stamina > 0) {
      runner.stamina = Math.max(0, runner.stamina - cost);
    }
    let gain = runner.pace + profile.pace;
    if (runner.stamina <= 0) {
      gain = Math.floor(gain / 2);
    }
    runner.distance += gain;
    const evade = profile.evade + (runner.stamina > 0 ? 1 : 0);
    const pressure = Math.floor(runner.distance / 60) + Math.floor(tickNo / 3) + 1;
    if (pressure > evade) {
      runner.health -= (pressure - evade) * 2;
    }
    if (runner.archetype === "MEDIC" && tickNo % 5 === 0 && runner.health < HEALTH_CAP) {
      runner.health = Math.min(HEALTH_CAP, runner.health + 3);
    }
    if (runner.archetype === "SCAV" && tickNo % 3 === 0) {
      runner.supplies = Math.min(SUPPLY_CAP, runner.supplies + 2);
    }
    if (tickNo % 4 === 0) {
      runner.supplies = Math.min(SUPPLY_CAP, runner.supplies + 1);
    }
    refreshRunner(runner);
  }

  function tick(n) {
    journal.record("TICK", registry.snapshot());
    for (let step = 0; step < n; step += 1) {
      const current = registry.advanceTick();
      for (const runner of registry.all()) {
        if (!isActive(runner)) {
          continue;
        }
        advance(runner, current);
      }
    }
    const counts = registry.statusCounts();
    return {
      ok: true,
      lines: [`TICK tick=${registry.tickValue()} active=${counts.ACTIVE} downed=${counts.DOWNED} extracted=${counts.EXTRACTED}`],
    };
  }

  function restock(rid, units) {
    const runner = registry.get(rid);
    if (runner === null) {
      return { ok: false, code: "NOT_FOUND" };
    }
    if (!isActive(runner)) {
      return { ok: false, code: "NOT_ACTIVE" };
    }
    journal.record("RESTOCK", registry.snapshot());
    runner.supplies = Math.min(SUPPLY_CAP, runner.supplies + units);
    refreshRunner(runner);
    return {
      ok: true,
      lines: [`RESTOCK runner=${runner.rid} supplies=${runner.supplies} score=${runner.score}`],
    };
  }

  function engage(rid, zombies) {
    const runner = registry.get(rid);
    if (runner === null) {
      return { ok: false, code: "NOT_FOUND" };
    }
    if (!isActive(runner)) {
      return { ok: false, code: "NOT_ACTIVE" };
    }
    if (runner.supplies < 1) {
      return { ok: false, code: "NO_SUPPLIES" };
    }
    journal.record("ENGAGE", registry.snapshot());
    runner.supplies -= 1;
    const profile = CLASS_PROFILE[runner.archetype];
    const attack = 4 + profile.weapon + runner.pace + Math.floor(runner.stamina / 6);
    const killed = Math.min(zombies, attack);
    const damage = (zombies - killed) * 3;
    runner.kills += killed;
    runner.health -= damage;
    refreshRunner(runner);
    return {
      ok: true,
      lines: [`ENGAGE runner=${runner.rid} kills=${killed} damage=${damage} health=${runner.health} status=${runner.status} score=${runner.score}`],
    };
  }

  function rollback(steps) {
    if (!journal.canRollback(steps)) {
      return { ok: false, code: "ROLLBACK_RANGE" };
    }
    const { state } = journal.rollback(steps);
    registry.restore(state);
    return {
      ok: true,
      lines: [`ROLLBACK steps=${steps} tick=${registry.tickValue()} runners=${registry.count()}`],
    };
  }

  return { deploy, tick, restock, engage, rollback };
}

module.exports = { createEngine };
