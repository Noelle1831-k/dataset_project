"use strict";

const { adjustedPower, makeUnit } = require("./domain");
const { createJournal } = require("./journal");
const {
  fail,
  decodeId,
  decodeInt,
  decodeRole,
  decodeText,
  requireKeys,
} = require("./lexer");
const { createRegistry } = require("./registry");

const ZERO_BATTLE = () => ({
  wins: 0,
  losses: 0,
  totalScore: 0,
  bestScore: 0,
  lastWave: 0,
});

function createEngine() {
  const registry = createRegistry();
  const battle = ZERO_BATTLE();
  const journal = createJournal(registry.units, battle);
  let tick = 0;

  function commit() {
    journal.commit(registry.units, battle);
    tick += 1;
  }

  function recruit(fields) {
    requireKeys(fields, ["id", "name", "role", "power", "stamina", "cost"]);
    const uid = decodeId(fields);
    const name = decodeText(fields, "name", 24);
    const role = decodeRole(fields);
    const power = decodeInt(fields, "power", 0, 999);
    const stamina = decodeInt(fields, "stamina", 0, 999);
    const cost = decodeInt(fields, "cost", 1, 99);
    if (registry.find(uid) !== undefined) {
      fail("DUPLICATE");
    }
    const unit = makeUnit(uid, name, role, power, stamina, cost);
    if (!registry.add(unit)) {
      fail("FULL");
    }
    commit();
    return ["OK RECRUIT " + uid + " units=" + registry.count()];
  }

  function update(fields) {
    requireKeys(fields, ["id", "power", "stamina", "cost"]);
    const uid = decodeId(fields);
    const power = decodeInt(fields, "power", 0, 999, false, null);
    const stamina = decodeInt(fields, "stamina", 0, 999, false, null);
    const cost = decodeInt(fields, "cost", 1, 99, false, null);
    if (power === null && stamina === null && cost === null) {
      fail("MISSING");
    }
    const changed = registry.update(uid, power, stamina, cost);
    if (changed === undefined) {
      fail("NOT_FOUND");
    }
    commit();
    return ["OK UPDATE " + uid + " power=" + changed.power +
      " stamina=" + changed.stamina + " cost=" + changed.cost];
  }

  function remove(fields) {
    requireKeys(fields, ["id"]);
    const uid = decodeId(fields);
    if (registry.remove(uid) === undefined) {
      fail("NOT_FOUND");
    }
    commit();
    return ["OK REMOVE " + uid + " units=" + registry.count()];
  }

  function drill(fields) {
    requireKeys(fields, ["wave"]);
    const wave = decodeInt(fields, "wave", 1, 20, false, 1);
    const active = registry.units.filter((unit) => unit.active === 1);
    if (active.length === 0) {
      fail("EMPTY");
    }
    let attack = 0;
    let defense = 0;
    for (const unit of active) {
      attack += adjustedPower(unit);
      defense += unit.stamina;
    }
    attack += 7 * active.length + wave * 3;
    defense += 5 * active.length;
    const enemyAttack = 50 + wave * 17;
    const enemyDefense = 70 + wave * 12;
    const teamEdge = attack + Math.floor(defense / 2);
    const enemyEdge = enemyAttack + Math.floor(enemyDefense / 2);
    const margin = teamEdge - enemyEdge;
    const won = teamEdge >= enemyEdge;
    let score = 0;
    if (won) {
      score = 500 + margin * 3 + active.length * 10;
      battle.wins += 1;
    } else {
      score = Math.max(0, 200 + margin * 2);
      battle.losses += 1;
    }
    battle.totalScore += score;
    if (score > battle.bestScore) {
      battle.bestScore = score;
    }
    battle.lastWave = wave;
    commit();
    const result = won ? "WIN" : "LOSS";
    return ["OK DRILL result=" + result + " wave=" + wave + " score=" + score +
      " attack=" + attack + " defense=" + defense + " enemy=" + enemyEdge +
      " wins=" + battle.wins + " losses=" + battle.losses];
  }

  function rollback(fields) {
    requireKeys(fields, ["steps"]);
    const steps = decodeInt(fields, "steps", 1, 16, false, 1);
    const restored = journal.rollback(steps);
    if (restored === null) {
      fail("HISTORY");
    }
    registry.units.length = 0;
    for (const unit of restored.units) {
      registry.units.push(unit);
    }
    battle.wins = restored.battle.wins;
    battle.losses = restored.battle.losses;
    battle.totalScore = restored.battle.totalScore;
    battle.bestScore = restored.battle.bestScore;
    battle.lastWave = restored.battle.lastWave;
    tick += 1;
    return ["OK ROLLBACK steps=" + steps + " units=" + registry.count() +
      " wins=" + battle.wins + " losses=" + battle.losses];
  }

  return { registry, battle, recruit, update, remove, drill, rollback };
}

module.exports = { createEngine };
