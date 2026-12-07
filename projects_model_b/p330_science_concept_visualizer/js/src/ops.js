"use strict";

const {
  fail, parseInteger, parsePairs,
} = require("./lexer");
const {
  makeConcept, normalizeId, withUpdates,
} = require("./domain");

const UPDATE_KEYS = new Set(["field", "difficulty", "depth", "title"]);

function createOperationEngine(registry, journal) {
  function register(tokens) {
    if (tokens.length !== 6) fail("ARGS");
    const concept = makeConcept(
      tokens[1], tokens[2], tokens[3], tokens[4], tokens[5],
      registry.allocateSeq(),
    );
    registry.add(concept);
    journal.record("register", concept.conceptId, null);
    return concept;
  }

  function update(tokens) {
    if (tokens.length < 3) fail("ARGS");
    const conceptId = normalizeId(tokens[1]);
    const current = registry.get(conceptId);
    if (current === undefined) fail("NOT_FOUND");
    const pairs = parsePairs(tokens.slice(2), UPDATE_KEYS);
    if (Object.keys(pairs).length === 0) fail("ARGS");
    const updated = withUpdates(current, pairs);
    registry.put(updated);
    journal.record("update", conceptId, current);
    return updated;
  }

  function remove(tokens) {
    if (tokens.length !== 2) fail("ARGS");
    const conceptId = normalizeId(tokens[1]);
    const current = registry.get(conceptId);
    if (current === undefined) fail("NOT_FOUND");
    const removed = registry.remove(conceptId);
    journal.record("remove", conceptId, removed);
    return removed;
  }

  function rollback(tokens) {
    if (tokens.length !== 2) fail("ARGS");
    const count = parseInteger(tokens[1]);
    if (count === null || count <= 0 || count > 100000) fail("BAD_ARG");
    if (journal.isEmpty()) fail("EMPTY");
    if (count > journal.size()) fail("RANGE");
    let reverted = 0;
    while (reverted < count) {
      const entry = journal.popLast();
      if (entry.before === null) {
        registry.remove(entry.conceptId);
      } else {
        registry.put(entry.before);
      }
      reverted += 1;
    }
    return reverted;
  }

  return { register, update, remove, rollback, registry, journal };
}

module.exports = { createOperationEngine, UPDATE_KEYS };
