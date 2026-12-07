"use strict";

const { createEntry, shouldAlert } = require("./domain");

function createOps(registry, journal) {
  function alertFor(entry) {
    return shouldAlert(entry)
      ? `ALERT path=${entry.path} threshold=1000000`
      : undefined;
  }

  function add(path, size, kind) {
    if (registry.get(path)) {
      return { message: "ERR EXISTS" };
    }
    const entry = createEntry(path, size, kind);
    if (!entry) {
      return { message: "ERR ARG" };
    }
    journal.record(path, false, undefined);
    if (!registry.put(entry)) {
      return { message: "ERR BOUNDS" };
    }
    return { message: `OK ADD path=${path} size=${size}`, alert: alertFor(entry) };
  }

  function update(path, size) {
    const old = registry.get(path);
    if (!old) {
      return { message: "ERR NOT_FOUND" };
    }
    const entry = createEntry(path, size, old.kind);
    if (!entry) {
      return { message: "ERR ARG" };
    }
    journal.record(path, true, old);
    registry.put(entry);
    return { message: `OK UPDATE path=${path} size=${size}`, alert: alertFor(entry) };
  }

  function remove(path) {
    const old = registry.get(path);
    if (!old) {
      return { message: "ERR NOT_FOUND" };
    }
    journal.record(path, true, old);
    registry.remove(path);
    return { message: `OK REMOVE path=${path}` };
  }

  function rollback(steps) {
    if (journal.depth() === 0) {
      return { message: "ERR EMPTY" };
    }
    const restored = journal.replay(registry, steps);
    return { message: `OK ROLLBACK steps=${steps} restored=${restored}` };
  }

  return { add, update, remove, rollback };
}

module.exports = { createOps };
