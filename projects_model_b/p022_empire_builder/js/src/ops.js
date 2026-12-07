"use strict";

const { decodeUint } = require("./lexer");
const {
  BUILD_SPECS, MAX_RESOURCE, MAX_ARMY, MAX_BUILDINGS, MAX_LEVEL, MAX_TURNS,
  validId, validType, raidDefense,
} = require("./domain");

function createOps(registry, journal) {
  const state = registry.state;

  function mark(action) {
    journal.record(registry.snapshot(), action);
  }

  function init(tokens) {
    const gold = decodeUint(tokens, "gold", 0, MAX_RESOURCE);
    const food = decodeUint(tokens, "food", 0, MAX_RESOURCE);
    const army = decodeUint(tokens, "army", 0, MAX_ARMY);
    registry.reset(gold, food, army);
    journal.clear();
    return `OK INIT turn=0 gold=${gold} food=${food} army=${army}`;
  }

  function build(tokens) {
    if (!state.active) return "ERR STATE";
    const buildId = tokens.id || "";
    const kind = tokens.type || "";
    if (!validId(buildId) || !validType(kind)) return "ERR ARG";
    const existing = registry.lookup(buildId);
    if (existing !== undefined && existing.type !== kind) return "ERR CONFLICT";
    if (existing !== undefined && existing.level >= MAX_LEVEL) return "ERR LIMIT";
    if (existing === undefined && registry.count() >= MAX_BUILDINGS) return "ERR LIMIT";
    const spec = BUILD_SPECS[kind];
    const factor = existing === undefined ? 1 : existing.level;
    const goldCost = spec.gold * factor;
    const foodCost = spec.food * factor;
    if (state.gold < goldCost || state.food < foodCost) return "ERR RESOURCE";
    mark("BUILD");
    state.gold -= goldCost;
    state.food -= foodCost;
    let building = existing;
    if (building === undefined) building = registry.add(buildId, kind);
    else building.level += 1;
    return `OK BUILD id=${buildId} type=${kind} level=${building.level} turn=${state.turn} gold=${state.gold} food=${state.food}`;
  }

  function recruit(tokens) {
    if (!state.active) return "ERR STATE";
    const count = decodeUint(tokens, "n", 1, 2000);
    const bonus = Math.floor(registry.barracksCount() * count / 10);
    const added = count + bonus;
    const goldCost = count * 2;
    if (state.gold < goldCost || state.food < count) return "ERR RESOURCE";
    if (state.army + added > MAX_ARMY) return "ERR LIMIT";
    mark("RECRUIT");
    state.gold -= goldCost;
    state.food -= count;
    state.army += added;
    return `OK RECRUIT requested=${count} added=${added} army=${state.army} gold=${state.gold} food=${state.food}`;
  }

  function raid(tokens) {
    if (!state.active) return "ERR STATE";
    const target = tokens.target || "";
    if (!validId(target) || target.length > 12) return "ERR ARG";
    const units = decodeUint(tokens, "units", 1, Math.min(100000, state.army));
    const defense = raidDefense(target);
    const power = units * 3 + registry.barracksCount() * 15;
    mark("RAID");
    state.raids += 1;
    if (power > defense) {
      const casualties = Math.min(units, Math.floor(defense / 5));
      const lootGold = 50 + defense;
      const lootFood = 30 + Math.floor(defense / 2);
      state.army -= casualties;
      state.gold = Math.min(MAX_RESOURCE, state.gold + lootGold);
      state.food = Math.min(MAX_RESOURCE, state.food + lootFood);
      state.wins += 1;
      return `OK RAID target=${target} result=WIN power=${power} defense=${defense} casualties=${casualties} loot_gold=${lootGold} loot_food=${lootFood} gold=${state.gold} food=${state.food} army=${state.army}`;
    }
    const casualties = Math.floor(units / 2) + units % 2;
    state.army -= casualties;
    state.losses += 1;
    return `OK RAID target=${target} result=LOSS power=${power} defense=${defense} casualties=${casualties} loot_gold=0 loot_food=0 gold=${state.gold} food=${state.food} army=${state.army}`;
  }

  function step(tokens) {
    if (!state.active) return "ERR STATE";
    const turns = decodeUint(tokens, "turns", 1, MAX_TURNS);
    mark("STEP");
    let foodYield = 0;
    let goldYield = 0;
    for (const item of Object.values(state.buildings)) {
      const spec = BUILD_SPECS[item.type];
      foodYield += spec.foodYield * item.level;
      goldYield += spec.goldYield * item.level;
    }
    let totalFood = 0;
    let totalGold = 0;
    let totalUpkeep = 0;
    let alerts = 0;
    for (let tick = 0; tick < turns; tick += 1) {
      state.turn += 1;
      state.food = Math.min(MAX_RESOURCE, state.food + foodYield);
      state.gold = Math.min(MAX_RESOURCE, state.gold + goldYield);
      totalFood += foodYield;
      totalGold += goldYield;
      const upkeep = Math.floor(state.army / 20);
      totalUpkeep += upkeep;
      if (state.food >= upkeep) {
        state.food -= upkeep;
      } else {
        state.food = 0;
        const loss = state.army ? Math.max(1, Math.floor(state.army / 10)) : 0;
        state.army = Math.max(0, state.army - loss);
        state.alerts += 1;
        alerts += 1;
      }
    }
    return `OK STEP turns=${turns} turn=${state.turn} gold=${state.gold} food=${state.food} army=${state.army} gold_gain=${totalGold} food_gain=${totalFood} upkeep=${totalUpkeep} alerts=${alerts}`;
  }

  function rollback(tokens) {
    if (!state.active) return "ERR STATE";
    const steps = decodeUint(tokens, "n", 1, 32);
    const snap = journal.take(steps);
    if (snap === undefined) return "ERR EMPTY";
    registry.load(snap);
    return `OK ROLLBACK n=${steps} turn=${state.turn} gold=${state.gold} food=${state.food} army=${state.army}`;
  }

  return { init, build, recruit, raid, step, rollback };
}

module.exports = { createOps };
