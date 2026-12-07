"use strict";

// Stateful operations with policy guards and optimistic journal snapshots.
const domain = require("./domain");
const { LexError, parseIdent, parseIntField } = require("./lexer");

function createOperations(registry, journal) {
  function requireActive() {
    if (!registry.isActive()) throw new LexError("STATE");
  }

  function initialize(fields) {
    const budget = parseIntField(fields, "budget", 1000, 0, 1000000);
    registry.reset(budget);
    journal.clear();
    return `OK INIT treasury=${budget} tick=0 buildings=0`;
  }

  function build(fields) {
    requireActive();
    const ident = parseIdent(fields, "id");
    const kind = parseIdent(fields, "kind");
    const district = parseIdent(fields, "district");
    if (registry.count() >= domain.MAX_BUILDINGS) throw new LexError("LIMIT");
    if (registry.get(ident) !== undefined) throw new LexError("EXISTS");
    const building = domain.makeBuilding(ident, kind, district);
    const cost = domain.KIND_PROFILES[building.kind].cost;
    if (registry.raw().treasury < cost) throw new LexError("FUNDS");
    journal.record(registry.snapshot(), "BUILD");
    registry.raw().treasury -= cost;
    registry.add(building);
    return `OK BUILD id=${ident} kind=${building.kind} district=${building.district}` +
      ` level=1 cost=${cost} treasury=${registry.raw().treasury}`;
  }

  function upgrade(fields) {
    requireActive();
    const ident = parseIdent(fields, "id");
    const building = registry.get(ident);
    if (building === undefined) throw new LexError("NOT_FOUND");
    if (building.level >= domain.MAX_LEVEL) throw new LexError("LIMIT");
    const cost = domain.KIND_PROFILES[building.kind].upgrade * building.level;
    if (registry.raw().treasury < cost) throw new LexError("FUNDS");
    journal.record(registry.snapshot(), "UPGRADE");
    registry.raw().treasury -= cost;
    building.level += 1;
    return `OK UPGRADE id=${ident} level=${building.level} cost=${cost}` +
      ` treasury=${registry.raw().treasury}`;
  }

  function demolish(fields) {
    requireActive();
    const ident = parseIdent(fields, "id");
    const building = registry.get(ident);
    if (building === undefined) throw new LexError("NOT_FOUND");
    const refund = Math.floor(
      domain.KIND_PROFILES[building.kind].cost * building.level / 4,
    );
    journal.record(registry.snapshot(), "DEMOLISH");
    registry.remove(ident);
    registry.raw().treasury += refund;
    return `OK DEMOLISH id=${ident} refund=${refund}` +
      ` treasury=${registry.raw().treasury} buildings=${registry.count()}`;
  }

  function step(fields) {
    requireActive();
    const ticks = parseIntField(fields, "n", 1, 1, 20);
    journal.record(registry.snapshot(), "STEP");
    let revenue = 0;
    let upkeep = 0;
    for (let index = 0; index < ticks; index += 1) {
      const totals = registry.totals();
      revenue = totals.tax;
      upkeep = totals.upkeep;
      const state = registry.raw();
      state.treasury += revenue - upkeep;
      const target = domain.targetPopulation(totals.capacity, totals.jobs);
      state.population = domain.movePopulation(state.population, target);
      const goal = domain.happinessTarget(state.population, totals.capacity, totals.jobs);
      state.happiness = domain.moveHappiness(state.happiness, goal);
      state.tick += 1;
    }
    const state = registry.raw();
    return `OK STEP ticks=${ticks} tick=${state.tick} treasury=${state.treasury}` +
      ` population=${state.population} happiness=${state.happiness}` +
      ` revenue=${revenue} upkeep=${upkeep}`;
  }

  function rollback(fields) {
    requireActive();
    const count = parseIntField(fields, "n", 1, 1, 10);
    if (!journal.canRollback(count)) throw new LexError("EMPTY");
    for (let index = 0; index < count; index += 1) {
      registry.restore(journal.popLast());
    }
    const state = registry.raw();
    return `OK ROLLBACK steps=${count} tick=${state.tick}` +
      ` treasury=${state.treasury} buildings=${registry.count()}`;
  }

  return { initialize, build, upgrade, demolish, step, rollback };
}

module.exports = { createOperations };
