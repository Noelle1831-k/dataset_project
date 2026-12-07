"use strict";

const { ACTIVE, DOWN, MAX_DAMAGE, buildPlayer, cloneCounters, createCounters } = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function createEngine() {
  let registry = createRegistry();
  let journal = createJournal();
  let counters = createCounters();
  let mode = "team";
  let limit = 8;

  function saveState() {
    journal.push(registry.snapshot(), counters);
  }

  function init(nextMode, nextLimit) {
    mode = nextMode;
    limit = nextMode === "duel" ? 2 : nextLimit;
    registry = createRegistry();
    journal = createJournal();
    counters = createCounters();
    return "OK INIT mode=" + mode + " limit=" + String(limit);
  }

  function register(pid, hero, team, attack, defense) {
    if (registry.players.length >= limit) {
      return "ERR ARENA_FULL";
    }
    if (registry.find(pid) !== null) {
      return "ERR DUPLICATE";
    }
    saveState();
    const player = buildPlayer(pid, hero, team, attack, defense);
    registry.add(player);
    counters.total_registered += 1;
    journal.record("REGISTER id=" + pid);
    return "OK REGISTER id=" + pid + " hp=" + String(player.max_hp);
  }

  function strike(attacker, target, power) {
    const source = registry.find(attacker);
    const victim = registry.find(target);
    if (source === null || victim === null) {
      return "ERR NOT_FOUND";
    }
    if (source.pid === victim.pid) {
      return "ERR SELF_TARGET";
    }
    if (source.status !== ACTIVE) {
      return "ERR ATTACKER_DOWN";
    }
    if (victim.status !== ACTIVE) {
      return "ERR TARGET_DOWN";
    }
    if (source.team === victim.team) {
      return "ERR FRIENDLY_FIRE";
    }
    saveState();
    const raw = source.attack + power - victim.defense;
    const damage = Math.min(MAX_DAMAGE, Math.max(1, raw));
    victim.hp = Math.max(0, victim.hp - damage);
    source.damage += damage;
    counters.total_strikes += 1;
    counters.total_damage += damage;
    if (victim.hp === 0) {
      victim.status = DOWN;
      source.wins += 1;
      victim.losses += 1;
      counters.knockouts += 1;
    }
    journal.record("STRIKE " + attacker + ">" + target);
    return "OK STRIKE attacker=" + attacker + " target=" + target +
      " damage=" + String(damage) + " hp=" + String(victim.hp) +
      " status=" + victim.status;
  }

  function remove(pid) {
    const player = registry.find(pid);
    if (player === null) {
      return "ERR NOT_FOUND";
    }
    saveState();
    registry.remove(pid);
    counters.total_removed += 1;
    journal.record("REMOVE id=" + pid);
    return "OK REMOVE id=" + pid + " roster=" + String(registry.players.length);
  }

  function rollback(steps) {
    const snapshot = journal.rewind(steps);
    if (snapshot === null) {
      return "ERR ROLLBACK_RANGE";
    }
    registry.restore(snapshot.players);
    counters = cloneCounters(snapshot.counters);
    return "OK ROLLBACK steps=" + String(steps) + " roster=" +
      String(registry.players.length) + " journal=" +
      String(journal.historySize());
  }

  return {
    get counters() {
      return counters;
    },
    get journal() {
      return journal;
    },
    get limit() {
      return limit;
    },
    get mode() {
      return mode;
    },
    get registry() {
      return registry;
    },
    init,
    register,
    remove,
    rollback,
    strike,
  };
}

module.exports = { createEngine };
