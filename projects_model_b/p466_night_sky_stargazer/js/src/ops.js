"use strict";

const { applyFields, makeObject } = require("./domain");
const { fail, splitPair } = require("./lexer");
const { CAPACITY } = require("./registry");

function createOperations(registry, journal) {
  function register(args) {
    const object = makeObject(args);
    if (registry.has(object.id)) fail("EXISTS");
    if (registry.count() >= CAPACITY) fail("CAPACITY");
    journal.push(registry.snapshot());
    registry.add(object);
    return object.id;
  }

  function update(args) {
    if (args.length < 2) fail("SYNTAX");
    const current = registry.get(args[0]);
    const changes = args.slice(1).map(splitPair);
    const updated = applyFields(current, changes);
    journal.push(registry.snapshot());
    registry.replace(updated);
    return updated.id;
  }

  function remove(args) {
    if (args.length !== 1) fail("SYNTAX");
    registry.get(args[0]);
    journal.push(registry.snapshot());
    registry.remove(args[0]);
    return args[0];
  }

  function rollback(steps) {
    const snapshot = journal.rollback(steps);
    if (snapshot !== null) registry.restore(snapshot);
    return steps;
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperations };
