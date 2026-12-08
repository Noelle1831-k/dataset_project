"use strict";
// Bounded pre-mutation snapshots and rollback replay.

const { parseIntStrict, requireKeys } = require("./lexer");

function cloneWorld(world) {
  return {
    initialized: world.initialized,
    supply: world.supply,
    capacity: world.capacity,
    tick: world.tick,
  };
}

function createJournal(limit) {
  const capacity = limit || 32;
  const history = [];

  function clear() {
    history.length = 0;
  }

  function depth() {
    return history.length;
  }

  function record(world, registry) {
    history.push({ world: cloneWorld(world), units: registry.snapshot() });
    while (history.length > capacity) {
      history.shift();
    }
  }

  function restoreLast(steps, world, registry) {
    if (steps < 1 || steps > history.length) {
      return false;
    }
    const index = history.length - steps;
    const saved = history[index];
    world.initialized = saved.world.initialized;
    world.supply = saved.world.supply;
    world.capacity = saved.world.capacity;
    world.tick = saved.world.tick;
    registry.restore(saved.units);
    history.length = index;
    return true;
  }

  function rollback(parsed, world, registry) {
    if (!world.initialized) {
      return { ok: false, lines: ["ERR NO_INIT"] };
    }
    if (requireKeys(parsed, ["steps"])) {
      return { ok: false, lines: ["ERR SYNTAX"] };
    }
    const steps = parseIntStrict(parsed.args.steps, 1, 32);
    if (steps.error) {
      return { ok: false, lines: [`ERR ${steps.error}`] };
    }
    if (!restoreLast(steps.value, world, registry)) {
      return { ok: false, lines: ["ERR HISTORY"] };
    }
    return { ok: true, lines: [
      `OK ROLLBACK steps=${steps.value} tick=${world.tick} units=${registry.count()}`,
    ] };
  }

  return { clear, depth, record, restoreLast, rollback };
}

module.exports = { createJournal };
