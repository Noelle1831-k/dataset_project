"use strict";

const lexer = require("./lexer");
const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

const MAX_UPGRADE = 9;
const CLEAR_BOUNTY = 100;

function fail(code) {
  return { ok: false, lines: ["ERR " + code], stop: false };
}

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  let state = null;

  function getState() {
    return state;
  }

  function snapshot() {
    journal.record(state, registry.list());
  }

  function handleInit(args) {
    if (!lexer.exactly(args, ["weapon"], ["level"])) {
      return fail("BAD_ARG");
    }
    const weapon = args.weapon;
    if (domain.weaponBonus(weapon) === null) {
      return fail("BAD_ARG");
    }
    let level = 0;
    if (Object.prototype.hasOwnProperty.call(args, "level")) {
      level = lexer.parseInteger(args.level, 0, lexer.MAX_LEVEL);
      if (level === null) {
        return fail("BAD_ARG");
      }
    }
    state = { level, weapon, score: 0, kills: 0, turn: 0, upgrades: { atk: 0, def: 0, spd: 0 } };
    const wave = [];
    for (let eid = 1; eid <= domain.waveSize(level); eid += 1) {
      wave.push(domain.makeEnemy(eid, level));
    }
    registry.reset(wave);
    journal.clear();
    return {
      ok: true,
      lines: ["INIT level=" + level + " weapon=" + weapon + " enemies=" + registry.size() +
        " hp_pool=" + domain.hpPool(level)],
      stop: false,
    };
  }

  function handleEngage(args) {
    if (state === null) {
      return fail("NO_RUN");
    }
    if (!lexer.exactly(args, ["id", "power"])) {
      return fail("BAD_ARG");
    }
    const eid = lexer.parseInteger(args.id, 1, lexer.MAX_EID);
    const power = lexer.parseInteger(args.power, 1, lexer.MAX_POWER);
    if (eid === null || power === null) {
      return fail("BAD_ARG");
    }
    const enemy = registry.get(eid);
    if (enemy === undefined) {
      return fail("NOT_FOUND");
    }
    if (!enemy.alive) {
      return fail("ENEMY_DOWN");
    }
    snapshot();
    const dmg = domain.resolveDamage(power, state.weapon, state.upgrades.atk, enemy.def);
    enemy.hp -= dmg;
    if (enemy.hp < 0) {
      enemy.hp = 0;
    }
    enemy.damage += dmg;
    state.score += dmg;
    state.turn += 1;
    const lines = ["HIT id=" + eid + " dmg=" + dmg + " hp=" + enemy.hp + " score=" + state.score];
    if (enemy.hp === 0) {
      enemy.alive = false;
      const bonus = domain.killBonus(enemy.max_hp);
      state.kills += 1;
      state.score += bonus;
      lines.push("KILL id=" + eid + " bonus=" + bonus + " kills=" + state.kills + " score=" + state.score);
      if (registry.aliveCount() === 0) {
        state.score += CLEAR_BOUNTY;
        lines.push("WAVE_CLEAR bonus=" + CLEAR_BOUNTY + " score=" + state.score);
      }
    }
    return { ok: true, lines, stop: false };
  }

  function handleUpgrade(args) {
    if (state === null) {
      return fail("NO_RUN");
    }
    if (!lexer.exactly(args, ["stat"])) {
      return fail("BAD_ARG");
    }
    const stat = args.stat;
    if (!domain.isStat(stat)) {
      return fail("BAD_ARG");
    }
    const level = state.upgrades[stat];
    if (level >= MAX_UPGRADE) {
      return fail("BAD_ARG");
    }
    const cost = domain.upgradeCost(level);
    if (state.score < cost) {
      return fail("LOW_SCORE");
    }
    snapshot();
    state.score -= cost;
    state.upgrades[stat] = level + 1;
    state.turn += 1;
    return {
      ok: true,
      lines: ["UPGRADE stat=" + stat + " level=" + (level + 1) + " cost=" + cost + " score=" + state.score],
      stop: false,
    };
  }

  function handleRollback(args) {
    if (state === null) {
      return fail("NO_RUN");
    }
    if (!lexer.exactly(args, ["steps"])) {
      return fail("BAD_ARG");
    }
    const steps = lexer.parseInteger(args.steps, 1, lexer.MAX_STEPS);
    if (steps === null) {
      return fail("BAD_ARG");
    }
    const shot = journal.rollback(steps);
    if (shot === null) {
      return fail("NO_HISTORY");
    }
    state = shot.state;
    registry.load(shot.items);
    return {
      ok: true,
      lines: ["ROLLBACK steps=" + steps + " score=" + state.score + " kills=" + state.kills +
        " turn=" + state.turn + " alive=" + registry.aliveCount()],
      stop: false,
    };
  }

  return { getState, registry, journal, handleInit, handleEngage, handleUpgrade, handleRollback };
}

module.exports = { createEngine, MAX_UPGRADE, CLEAR_BOUNTY };
