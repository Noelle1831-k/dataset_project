"use strict";

const {
  CAPACITY,
  buildModule,
  densityFor,
  moduleTotal,
  statusFor,
} = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function success(line) {
  return { code: null, line };
}

function failure(code) {
  return { code, line: null };
}

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(module) {
    if (registry.count() >= CAPACITY) return failure("FULL");
    if (registry.has(module.id)) return failure("EXISTS");
    journal.record(module.id, null);
    registry.add(module);
    const total = moduleTotal(module);
    const status = statusFor(module.loc);
    const density = densityFor(module.loc, total);
    return success(
      `OK REGISTER id=${module.id} total=${total} status=${status} density=${density}`
    );
  }

  function update(id, field, value) {
    const current = registry.get(id);
    if (current === undefined) return failure("NOTFOUND");
    journal.record(id, current);
    const values = {
      loc: current.loc,
      comments: current.comments,
      blanks: current.blanks,
      deps: current.deps,
    };
    values[field] = value;
    const updated = buildModule(id, current.lang, values);
    registry.put(updated);
    return success(
      `OK UPDATE id=${id} field=${field} value=${value} status=${statusFor(updated.loc)}`
    );
  }

  function remove(id) {
    const current = registry.get(id);
    if (current === undefined) return failure("NOTFOUND");
    journal.record(id, current);
    registry.remove(id);
    return success(`OK REMOVE id=${id} remaining=${registry.count()}`);
  }

  function rollback(steps) {
    if (journal.depth() === 0) return failure("EMPTY");
    const applied = journal.rollback(registry, steps);
    return success(`OK ROLLBACK applied=${applied} journal=${journal.depth()}`);
  }

  return { registry, journal, register, update, remove, rollback };
}

module.exports = { createOperationEngine };
