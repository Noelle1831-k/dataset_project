"use strict";

const { createDataset, datasetSize } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function fail(error) {
  return { line: null, error };
}

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal(registry.exportState());

  function applyRegister(name, raw) {
    const dataset = createDataset(name, raw);
    if (dataset === null) {
      return fail("BAD_ARG");
    }
    if (!registry.register(dataset)) {
      return fail("EXISTS");
    }
    journal.record("REGISTER " + name, registry.exportState());
    return { line: "OK REGISTER " + name + " n=" + datasetSize(dataset), error: null };
  }

  function applyUpdate(name, raw) {
    const dataset = createDataset(name, raw);
    if (dataset === null) {
      return fail("BAD_ARG");
    }
    if (!registry.update(dataset)) {
      return fail("NOT_FOUND");
    }
    journal.record("UPDATE " + name, registry.exportState());
    return { line: "OK UPDATE " + name + " n=" + datasetSize(dataset), error: null };
  }

  function applyRemove(name) {
    if (!registry.remove(name)) {
      return fail("NOT_FOUND");
    }
    journal.record("REMOVE " + name, registry.exportState());
    return { line: "OK REMOVE " + name, error: null };
  }

  function applyRollback(steps) {
    const result = journal.rollback(steps);
    if (result === null) {
      return fail("RANGE");
    }
    registry.restoreState(result.state);
    return {
      line: "OK ROLLBACK " + steps + " version=" + result.version +
        " datasets=" + registry.count(),
      error: null,
    };
  }

  return { registry, journal, applyRegister, applyUpdate, applyRemove, applyRollback };
}

module.exports = { createOperationEngine };
