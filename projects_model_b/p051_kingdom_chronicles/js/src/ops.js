"use strict";

const {
  ASSETS,
  MAX_LEVEL,
  MAX_TROOPS,
  MIN_MARCH,
  assetIndex,
  cloneKingdom,
  developCost,
  garrisonFor,
  makeKingdom,
  marchPower,
  recruitCost,
  scoreOf,
} = require("./domain");

class OperationError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

/** Stateful policy layer; every accepted write is journaled first. */
function createEngine(registry, journal) {
  function found(kid, house, gold, grain) {
    if (registry.has(kid)) {
      throw new OperationError("DUP");
    }
    const kingdom = makeKingdom(kid, house, gold, grain);
    journal.capture(kid, null, "FOUND", registry.turn);
    registry.add(kingdom);
    registry.turn += 1;
    return ["OK FOUND id=" + kid + " score=" + scoreOf(kingdom)];
  }

  function develop(kid, asset) {
    const kingdom = registry.get(kid);
    if (kingdom === null) {
      throw new OperationError("NOT_FOUND");
    }
    let slot = 0;
    try {
      slot = assetIndex(asset);
    } catch (error) {
      throw new OperationError("NOT_FOUND");
    }
    const name = ASSETS[slot];
    const level = kingdom.assets[name];
    if (level >= MAX_LEVEL) {
      throw new OperationError("LIMIT");
    }
    const cost = developCost(level);
    if (kingdom.gold < cost) {
      throw new OperationError("FUNDS");
    }
    journal.capture(kid, cloneKingdom(kingdom), "DEVELOP", registry.turn);
    kingdom.gold -= cost;
    kingdom.assets[name] = level + 1;
    registry.turn += 1;
    return ["OK DEVELOP id=" + kid + " asset=" + name + " level=" + (level + 1) +
      " gold=" + kingdom.gold];
  }

  function recruit(kid, troops) {
    const kingdom = registry.get(kid);
    if (kingdom === null) {
      throw new OperationError("NOT_FOUND");
    }
    if (kingdom.troops + troops > MAX_TROOPS) {
      throw new OperationError("LIMIT");
    }
    const cost = recruitCost(troops);
    if (kingdom.gold < cost.gold || kingdom.grain < cost.grain) {
      throw new OperationError("FUNDS");
    }
    journal.capture(kid, cloneKingdom(kingdom), "RECRUIT", registry.turn);
    kingdom.gold -= cost.gold;
    kingdom.grain -= cost.grain;
    kingdom.troops += troops;
    registry.turn += 1;
    return ["OK RECRUIT id=" + kid + " troops=" + kingdom.troops + " gold=" +
      kingdom.gold + " grain=" + kingdom.grain];
  }

  function march(kid, index, territory, sent) {
    const kingdom = registry.get(kid);
    if (kingdom === null) {
      throw new OperationError("NOT_FOUND");
    }
    if (sent < MIN_MARCH) {
      throw new OperationError("RANGE");
    }
    if (kingdom.troops < sent) {
      throw new OperationError("LIMIT");
    }
    journal.capture(kid, cloneKingdom(kingdom), "MARCH", registry.turn);
    const power = marchPower(sent, kingdom.assets.barracks, kingdom.assets.wall);
    const garrison = garrisonFor(index);
    const victory = power > garrison;
    const casualties = victory ? Math.floor(sent / 4) : Math.floor(sent / 2);
    kingdom.troops -= casualties;
    if (victory) {
      kingdom.held.add(territory);
      kingdom.gold += index * 10;
      kingdom.grain += index * 5;
    }
    kingdom.status = kingdom.troops > 0 || kingdom.gold > 0 ? "active" : "fallen";
    registry.turn += 1;
    return ["OK MARCH id=" + kid + " target=" + territory + " result=" +
      (victory ? "VICTORY" : "DEFEAT") + " casualties=" + casualties + " troops=" +
      kingdom.troops + " territories=" + kingdom.held.size];
  }

  return { found, develop, recruit, march };
}

module.exports = { OperationError, createEngine };
