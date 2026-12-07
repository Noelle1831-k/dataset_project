"use strict";

const lexer = require("./lexer");
const domain = require("./domain");

function createEngine(registry, journal) {
  let state = null;

  function optionalInt(pairs, name, fallback, low, high) {
    if (!Object.prototype.hasOwnProperty.call(pairs, name)) return fallback;
    const value = lexer.decodeInt(pairs[name]);
    if (value === null || value < low || value > high) return undefined;
    return value;
  }

  function affordable(cost) {
    return state.gold >= cost[0] && state.mana >= cost[1] && state.wood >= cost[2];
  }

  function shortage(cost) {
    return "ERR INSUFFICIENT need_gold=" + cost[0] + " need_mana=" + cost[1]
      + " need_wood=" + cost[2];
  }

  function stateLine(prefix) {
    return prefix + " tick=" + state.tick + " buildings=" + registry.count()
      + " gold=" + state.gold + " mana=" + state.mana + " wood=" + state.wood
      + " pop=" + state.population + " happy=" + state.happiness;
  }

  function reset(pairs) {
    const gold = optionalInt(pairs, "gold", domain.DEFAULT_STATE[0], 0, 1000000);
    const mana = optionalInt(pairs, "mana", domain.DEFAULT_STATE[1], 0, 1000000);
    const wood = optionalInt(pairs, "wood", domain.DEFAULT_STATE[2], 0, 1000000);
    const pop = optionalInt(pairs, "pop", domain.DEFAULT_STATE[3], 0, 100000);
    const happy = optionalInt(pairs, "happy", domain.DEFAULT_STATE[4], 0, 10000);
    for (const value of [gold, mana, wood, pop, happy]) {
      if (value === undefined) return ["ERR BAD_VALUE"];
    }
    state = { tick: 0, gold, mana, wood, population: pop, happiness: happy };
    registry.reset([]);
    journal.clear();
    return [stateLine("INIT")];
  }

  function build(pairs) {
    const id = lexer.decodeId(pairs.id);
    const type = lexer.decodeType(pairs.type);
    const x = lexer.decodeInt(pairs.x);
    const y = lexer.decodeInt(pairs.y);
    const tier = optionalInt(pairs, "tier", 1, 1, domain.MAX_TIER);
    if (id === null || type === null || tier === undefined) return ["ERR BAD_VALUE"];
    if (x === null || y === null) return ["ERR BAD_VALUE"];
    if (x < 0 || x >= domain.GRID_LIMIT || y < 0 || y >= domain.GRID_LIMIT) {
      return ["ERR OUT_OF_BOUNDS"];
    }
    if (registry.find(id) !== undefined) return ["ERR DUPLICATE id=" + id];
    if (registry.occupied(x, y)) return ["ERR OCCUPIED"];
    const cost = domain.buildCost(type, tier);
    if (!affordable(cost)) return [shortage(cost)];
    journal.capture("BUILD", state, registry.items());
    state.gold -= cost[0];
    state.mana -= cost[1];
    state.wood -= cost[2];
    registry.add(domain.makeBuilding(id, type, tier, x, y, state.tick, cost));
    return ["BUILD id=" + id + " type=" + type + " tier=" + tier + " x=" + x + " y="
      + y + " cost_gold=" + cost[0] + " cost_mana=" + cost[1] + " cost_wood=" + cost[2]];
  }

  function upgrade(pairs) {
    const id = lexer.decodeId(pairs.id);
    if (id === null) return ["ERR BAD_VALUE"];
    const item = registry.find(id);
    if (item === undefined) return ["ERR NOT_FOUND id=" + id];
    if (item.tier >= domain.MAX_TIER) return ["ERR MAX_TIER id=" + id];
    const cost = domain.upgradeCost(item.type, item.tier + 1);
    if (!affordable(cost)) return [shortage(cost)];
    journal.capture("UPGRADE", state, registry.items());
    state.gold -= cost[0];
    state.mana -= cost[1];
    state.wood -= cost[2];
    item.tier += 1;
    item.investedGold += cost[0];
    item.investedMana += cost[1];
    item.investedWood += cost[2];
    return ["UPGRADE id=" + id + " tier=" + item.tier + " cost_gold=" + cost[0]
      + " cost_mana=" + cost[1] + " cost_wood=" + cost[2]];
  }

  function demolish(pairs) {
    const id = lexer.decodeId(pairs.id);
    if (id === null) return ["ERR BAD_VALUE"];
    const item = registry.find(id);
    if (item === undefined) return ["ERR NOT_FOUND id=" + id];
    const refund = [
      Math.floor(item.investedGold * 25 / 100),
      Math.floor(item.investedMana * 25 / 100),
      Math.floor(item.investedWood * 25 / 100),
    ];
    journal.capture("DEMOLISH", state, registry.items());
    registry.remove(id);
    state.gold += refund[0];
    state.mana += refund[1];
    state.wood += refund[2];
    return ["DEMOLISH id=" + id + " refund_gold=" + refund[0] + " refund_mana="
      + refund[1] + " refund_wood=" + refund[2]];
  }

  function stepOnce() {
    let goldProd = 0, manaProd = 0, woodProd = 0, joy = 0;
    let goldUpkeep = 0, manaUpkeep = 0;
    for (const item of registry.items()) {
      const rates = domain.productionRates(item);
      const upkeep = domain.buildingUpkeep(item);
      goldProd += rates[0];
      manaProd += rates[1];
      woodProd += rates[2];
      joy += rates[3];
      goldUpkeep += upkeep[0];
      manaUpkeep += upkeep[1];
    }
    state.gold += goldProd;
    state.mana += manaProd;
    state.wood += woodProd;
    let shortages = 0;
    if (state.gold < goldUpkeep) {
      state.gold = 0;
      shortages += 1;
    } else {
      state.gold -= goldUpkeep;
    }
    if (state.mana < manaUpkeep) {
      state.mana = 0;
      shortages += 1;
    } else {
      state.mana -= manaUpkeep;
    }
    const capacity = domain.populationCapacity(registry.items());
    const overcrowded = Math.max(0, state.population - capacity);
    joy -= shortages * 120 + overcrowded * 40;
    state.happiness = Math.min(10000, Math.max(0, state.happiness + joy));
    if (shortages > 0) {
      state.population = Math.max(0, state.population - 1);
    } else if (state.happiness >= 4000 && state.population < capacity) {
      const growth = 1 + Math.floor(registry.count() / 4);
      state.population = Math.min(capacity, state.population + growth);
    }
    state.tick += 1;
  }

  function step(pairs) {
    const steps = lexer.decodeInt(pairs.n);
    if (steps === null || steps < 1 || steps > 20) return ["ERR BAD_VALUE"];
    journal.capture("STEP", state, registry.items());
    for (let index = 0; index < steps; index += 1) stepOnce();
    return [stateLine("STEP n=" + steps)];
  }

  function undo(pairs) {
    const steps = lexer.decodeInt(pairs.n);
    if (steps === null || steps < 1 || steps > 20) return ["ERR BAD_VALUE"];
    const snapshot = journal.undo(steps);
    if (snapshot === null) return ["ERR UNDO_EMPTY"];
    state = snapshot.state;
    registry.reset(snapshot.buildings);
    return [stateLine("UNDO n=" + steps)];
  }

  function getState() {
    return state;
  }

  return { reset, build, upgrade, demolish, step, undo, getState };
}

module.exports = { createEngine };
