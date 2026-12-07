"use strict";
// Stateful campaign operations with invariant checks and pre-state journaling.
const domain = require("./domain");
const lexer = require("./lexer");

function createEngine(registry, journal) {
  const empire = { gold: 0, troops: 0, capacity: 10000, turn: 0, captured: 0 };
  let ready = false;

  function captureFrame() {
    return { world: registry.snapshot(), empire: { ...empire } };
  }

  function init(fields) {
    const regions = lexer.intField(fields, "regions", null, 1, domain.MAX_REGIONS);
    if (regions.err !== null) return regions.err;
    const gold = lexer.intField(fields, "gold", null, 0, domain.MAX_GOLD);
    if (gold.err !== null) return gold.err;
    const troops = lexer.intField(fields, "troops", null, 0, domain.MAX_TROOPS);
    if (troops.err !== null) return troops.err;
    const fallback = Math.max(10000, troops.value);
    const capacity = lexer.intField(fields, "capacity", fallback, 1, domain.MAX_TROOPS);
    if (capacity.err !== null) return capacity.err;
    if (capacity.value < troops.value) return "ERR ARG_RANGE";
    registry.reset(regions.value);
    empire.gold = gold.value;
    empire.troops = troops.value;
    empire.capacity = capacity.value;
    empire.turn = 0;
    empire.captured = 0;
    journal.clear();
    ready = true;
    return `INIT REGIONS=${regions.value} GOLD=${gold.value} TROOPS=${troops.value} ` +
      `CAPACITY=${capacity.value}`;
  }

  function march(fields) {
    if (!ready) return "ERR NO_INIT";
    const region = lexer.intField(fields, "region", null, 1, domain.MAX_REGIONS);
    if (region.err !== null) return region.err;
    const committed = lexer.intField(fields, "troops", null, 1, domain.MAX_TROOPS);
    if (committed.err !== null) return committed.err;
    if (committed.value > empire.troops) return "ERR TROOPS";
    const target = registry.get(region.value);
    if (target === null) return "ERR NOT_FOUND";
    if (target.owner === 1) return "ERR OWNED";
    journal.record(captureFrame());
    const attack = committed.value * 100;
    const defense = domain.territoryPower(target);
    let lost = 0;
    let spoils = 0;
    let result = "repelled";
    if (attack > defense) {
      lost = Math.min(committed.value, Math.floor(defense / 100) + 1);
      spoils = target.value * 2;
      target.owner = 1;
      empire.gold += spoils;
      empire.captured += 1;
      result = "captured";
    } else {
      lost = Math.min(committed.value, Math.floor(committed.value / 2) + 1);
    }
    empire.troops -= lost;
    empire.turn += 1;
    return `MARCH RESULT=${result} REGION=${region.value} LOST=${lost} GAIN=${spoils} ` +
      `TROOPS=${empire.troops} GOLD=${empire.gold}`;
  }

  function recruit(fields) {
    if (!ready) return "ERR NO_INIT";
    const amount = lexer.intField(fields, "troops", null, 1, domain.MAX_TROOPS);
    if (amount.err !== null) return amount.err;
    if (amount.value > empire.capacity - empire.troops) return "ERR CAPACITY";
    const cost = amount.value * domain.RECRUIT_COST;
    if (cost > empire.gold) return "ERR GOLD";
    journal.record(captureFrame());
    empire.troops += amount.value;
    empire.gold -= cost;
    empire.turn += 1;
    return `RECRUIT ADDED=${amount.value} COST=${cost} TROOPS=${empire.troops} GOLD=${empire.gold}`;
  }

  function rollback(fields) {
    if (!ready) return "ERR NO_INIT";
    const steps = lexer.intField(fields, "steps", null, 1, 128);
    if (steps.err !== null) return steps.err;
    const frame = journal.rewind(steps.value);
    if (frame === null) return journal.size() === 0 ? "ERR EMPTY_JOURNAL" : "ERR RANGE";
    registry.restore(frame.world);
    Object.assign(empire, frame.empire);
    return `ROLLBACK STEPS=${steps.value} TURN=${empire.turn} GOLD=${empire.gold} ` +
      `TROOPS=${empire.troops} TERRITORIES=${registry.count()}`;
  }

  return { init, march, recruit, rollback, state: empire, isReady: () => ready };
}

module.exports = { createEngine };
