"use strict";
// Stateful mutation service coordinating registry and journal.
const { buildShape, mergeShape } = require("./domain");
const { createJournal } = require("./journal");
const { LexError, ensureKeys, readId, readInt } = require("./lexer");
const { createRegistry } = require("./registry");

const UPDATE_KEYS = ["id", "kind", "x", "y", "w", "h", "layer", "tint"];

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function define(pairs) {
    const shape = buildShape(pairs);
    registry.add(shape);
    const revision = journal.record(registry, "DEFINE");
    return `OK DEFINE id=${shape.id} area=${shape.area()} revision=${revision}`;
  }

  function update(pairs) {
    ensureKeys(pairs, UPDATE_KEYS);
    const ident = readId(pairs);
    const current = registry.get(ident);
    if (current === null) throw new LexError("NOT_FOUND");
    const updated = mergeShape(current, pairs);
    registry.replace(updated);
    const revision = journal.record(registry, "UPDATE");
    return `OK UPDATE id=${updated.id} area=${updated.area()} revision=${revision}`;
  }

  function remove(pairs) {
    ensureKeys(pairs, ["id"]);
    const ident = readId(pairs);
    registry.remove(ident);
    const revision = journal.record(registry, "REMOVE");
    return `OK REMOVE id=${ident} revision=${revision}`;
  }

  function rollback(pairs) {
    ensureKeys(pairs, ["steps"]);
    const steps = readInt(pairs, "steps", { required: true, low: 1, high: 10000 });
    const revision = journal.rollback(registry, steps);
    return `OK ROLLBACK revision=${revision} shapes=${registry.count()}`;
  }

  return { registry, journal, define, update, remove, rollback };
}

module.exports = { createEngine };
