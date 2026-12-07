"use strict";

const { LEVEL_MIN, LEVEL_MAX, VALUE_MIN, VALUE_MAX, targetFor, normalizeMode, applyRule } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  let initialized = false;
  let level = 0;
  let mode = "asc";
  let target = 0;
  let stepTotal = 0;
  let revision = 0;

  function record(action) {
    journal.push({ repo: registry.snapshot(), passes: stepTotal }, action);
  }

  function init(nextLevel, nextMode) {
    const canonical = normalizeMode(nextMode);
    if (canonical === null || nextLevel < LEVEL_MIN || nextLevel > LEVEL_MAX) {
      return { ok: false, code: "BOUNDS" };
    }
    registry.clear();
    journal.clear();
    initialized = true;
    level = nextLevel;
    mode = canonical;
    target = targetFor(level);
    stepTotal = 0;
    revision = 1;
    return { ok: true, level, mode, target };
  }

  function add(value) {
    if (!initialized) {
      return { ok: false, code: "STATE" };
    }
    if (value < VALUE_MIN || value > VALUE_MAX) {
      return { ok: false, code: "BOUNDS" };
    }
    record("ADD");
    const entity = registry.add(value);
    if (entity === null) {
      journal.pop();
      return { ok: false, code: "FULL" };
    }
    revision += 1;
    return { ok: true, id: entity.ident, value: entity.value, count: registry.count() };
  }

  function step(n) {
    if (!initialized) {
      return { ok: false, code: "STATE" };
    }
    if (registry.count() === 0) {
      return { ok: false, code: "EMPTY" };
    }
    record("STEP");
    for (const entry of registry.items) {
      entry.value = applyRule(entry.value, level, mode);
    }
    stepTotal += n;
    revision += 1;
    return {
      ok: true,
      n,
      passes: stepTotal,
      count: registry.count(),
      match: registry.valueCount(target),
      sum: registry.total(),
    };
  }

  function undo(n) {
    if (!initialized) {
      return { ok: false, code: "STATE" };
    }
    if (journal.count() === 0) {
      return { ok: false, code: "EMPTY" };
    }
    let actual = 0;
    while (actual < n) {
      const snapshot = journal.pop();
      if (snapshot === null) {
        break;
      }
      registry.restore(snapshot.repo);
      stepTotal = snapshot.passes;
      actual += 1;
    }
    revision += 1;
    return { ok: true, n: actual, count: registry.count(), passes: stepTotal, revision };
  }

  function alertFor(matched, count) {
    return count > 0 && matched >= Math.floor((count + 1) / 2);
  }

  return {
    registry,
    journal,
    init,
    add,
    step,
    undo,
    alertFor,
    get initialized() { return initialized; },
    get level() { return level; },
    get mode() { return mode; },
    get target() { return target; },
    get passes() { return stepTotal; },
    get revision() { return revision; },
  };
}

module.exports = { createOperationEngine };
