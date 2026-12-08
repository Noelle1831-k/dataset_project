"use strict";
// Mutating squad operations guarded by registration and budget policy.

const { boundedInt, exactKeys, tokenId } = require("./lexer");
const {
  READY, ASSIGNED, OPEN, CLEARED, FAILED,
  buildSniper, buildMission, sniperCost, powerOf, targetOf,
} = require("./domain");

function createOperations(registry, journal) {
  function online() {
    if (!registry.isOnline()) throw new Error("no_init");
  }

  function commit() {
    journal.commit(registry.snapshot());
  }

  function init(pairs) {
    exactKeys(pairs, ["budget"]);
    const budget = boundedInt(pairs.budget, 0, 1000000);
    if (registry.isOnline()) throw new Error("state");
    registry.reset(budget);
    journal.reset(registry.snapshot());
    return [`OK INIT budget=${budget}`];
  }

  function recruit(pairs) {
    online();
    exactKeys(pairs, ["id", "skill", "stealth", "weapon"]);
    const id = tokenId(pairs.id);
    const skill = boundedInt(pairs.skill, 0, 100);
    const stealth = boundedInt(pairs.stealth, 0, 100);
    const sniper = buildSniper(id, skill, stealth, pairs.weapon);
    if (registry.sniper(id)) throw new Error("dup");
    const cost = sniperCost(skill, stealth, sniper.weapon);
    if (registry.budget() < cost) throw new Error("budget");
    registry.addBudget(-cost);
    registry.addSniper(sniper);
    commit();
    return [`OK RECRUIT id=${id} cost=${cost} budget=${registry.budget()}`];
  }

  function mission(pairs) {
    online();
    exactKeys(pairs, ["id", "threat", "difficulty", "reward"]);
    const id = tokenId(pairs.id);
    const threat = boundedInt(pairs.threat, 10, 240);
    const difficulty = boundedInt(pairs.difficulty, 1, 5);
    const reward = boundedInt(pairs.reward, 0, 1000);
    const item = buildMission(id, threat, difficulty, reward);
    if (registry.mission(id)) throw new Error("dup");
    registry.addMission(item);
    commit();
    return [`OK MISSION id=${id} target=${threat + 8 * difficulty}`];
  }

  function assign(pairs) {
    online();
    exactKeys(pairs, ["sniper", "mission"]);
    const sniper = registry.sniper(tokenId(pairs.sniper));
    const item = registry.mission(tokenId(pairs.mission));
    if (!sniper || !item) throw new Error("not_found");
    if (sniper.status !== READY || item.status !== OPEN) {
      throw new Error("conflict");
    }
    sniper.status = ASSIGNED;
    item.status = ASSIGNED;
    item.sniper = sniper.id;
    commit();
    return [
      `OK ASSIGN sniper=${sniper.id} mission=${item.id} power=${powerOf(sniper)} target=${targetOf(item)}`,
    ];
  }

  function fire(pairs) {
    online();
    exactKeys(pairs, ["mission"]);
    const item = registry.mission(tokenId(pairs.mission));
    if (!item) throw new Error("not_found");
    if (item.status !== ASSIGNED) throw new Error("conflict");
    const sniper = registry.sniper(item.sniper);
    if (!sniper) throw new Error("state");
    const power = powerOf(sniper);
    const target = targetOf(item);
    sniper.status = READY;
    let result;
    let extra;
    if (power >= target) {
      item.status = CLEARED;
      sniper.cleared += 1;
      registry.addBudget(item.reward);
      result = "SUCCESS";
      extra = `reward=${item.reward}`;
    } else {
      item.status = FAILED;
      const penalty = 5 * item.difficulty;
      registry.addBudget(-penalty);
      result = "FAIL";
      extra = `penalty=${penalty}`;
    }
    commit();
    return [
      `OK FIRE mission=${item.id} result=${result} power=${power} target=${target} ${extra} budget=${registry.budget()}`,
    ];
  }

  return { init, recruit, mission, assign, fire };
}

module.exports = { createOperations };
