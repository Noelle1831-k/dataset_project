"use strict";

const { TRACKS, VEHICLES, advanceOne, createRacer, isActive } = require("./domain");
const { createJournal } = require("./journal");
const {
  LexError,
  parseChoice,
  parseId,
  parseIntBounded,
  rejectExtra,
  requireParams,
} = require("./lexer");
const { createRegistry } = require("./registry");

function createEngine() {
  // The service owns all mutable state; queries receive the registry directly.
  const registry = createRegistry();
  const journal = createJournal();
  let tick = 0;

  function capture() {
    journal.record(registry.snapshot(), tick);
  }

  function register(params) {
    rejectExtra(params, ["id", "track", "vehicle", "skill", "fuel", "boost"]);
    requireParams(params, ["id", "track", "vehicle"]);
    const racerId = parseId(params.id);
    const track = parseChoice(params.track, TRACKS);
    const vehicle = parseChoice(params.vehicle, VEHICLES);
    const skill = parseIntBounded(params.skill ?? "50", 0, 100);
    const fuel = parseIntBounded(params.fuel ?? "100", 0, 1000);
    const boost = parseIntBounded(params.boost ?? "0", 0, 20);
    if (registry.has(racerId)) {
      throw new LexError("DUPLICATE");
    }
    const racer = createRacer(racerId, track, vehicle, skill, fuel, boost);
    capture();
    registry.add(racer);
    return [`OK REGISTER id=${racerId} track=${track} vehicle=${vehicle}`];
  }

  function tune(params) {
    rejectExtra(params, ["id", "skill", "fuel", "boost"]);
    requireParams(params, ["id"]);
    const racerId = parseId(params.id);
    const updates = {};
    if (params.skill !== undefined) {
      updates.skill = parseIntBounded(params.skill, 0, 100);
    }
    if (params.fuel !== undefined) {
      updates.fuel = parseIntBounded(params.fuel, 0, 1000);
    }
    if (params.boost !== undefined) {
      updates.boost = parseIntBounded(params.boost, 0, 20);
    }
    if (Object.keys(updates).length === 0) {
      throw new LexError("ARG");
    }
    const racer = registry.get(racerId);
    if (racer === undefined) {
      throw new LexError("NOT_FOUND");
    }
    capture();
    Object.assign(racer, updates);
    return [`OK TUNE id=${racerId} skill=${racer.skill} fuel=${racer.fuel} boost=${racer.boost}`];
  }

  function advance(params) {
    rejectExtra(params, ["steps"]);
    requireParams(params, ["steps"]);
    const steps = parseIntBounded(params.steps, 1, 100);
    if (registry.activeCount() === 0) {
      throw new LexError("EMPTY");
    }
    capture();
    for (let step = 0; step < steps; step += 1) {
      if (!registry.values().some(isActive)) {
        break;
      }
      tick += 1;
      for (const racer of registry.values()) {
        advanceOne(racer, tick);
      }
    }
    return [`OK ADVANCE steps=${steps} tick=${tick} active=${registry.activeCount()}`];
  }

  function remove(params) {
    rejectExtra(params, ["id"]);
    requireParams(params, ["id"]);
    const racerId = parseId(params.id);
    if (!registry.has(racerId)) {
      throw new LexError("NOT_FOUND");
    }
    capture();
    registry.remove(racerId);
    return [`OK REMOVE id=${racerId}`];
  }

  function rollback(params) {
    rejectExtra(params, ["steps"]);
    requireParams(params, ["steps"]);
    const steps = parseIntBounded(params.steps, 1, 50);
    if (journal.size() === 0) {
      throw new LexError("EMPTY");
    }
    if (steps > journal.size()) {
      throw new LexError("RANGE");
    }
    const frame = journal.restore(steps);
    registry.replace(frame.racers);
    tick = frame.tick;
    return [`OK ROLLBACK restored=${steps} tick=${tick}`];
  }

  return {
    registry,
    journal,
    getTick: () => tick,
    register,
    tune,
    advance,
    remove,
    rollback,
  };
}

module.exports = { createEngine };
