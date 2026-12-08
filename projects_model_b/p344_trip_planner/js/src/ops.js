"use strict";
const { parseInteger } = require("./lexer");
const { parseRoute, parseUpdate, applyUpdate } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(tokens) {
    const route = parseRoute(tokens);
    if (route === null) return "ERR SYNTAX";
    if (registry.has(route.id)) return "ERR EXISTS";
    registry.put(route);
    journal.record(null, route);
    return `OK REGISTER ${route.id}`;
  }

  function update(tokens) {
    const decoded = parseUpdate(tokens);
    if (decoded === null) return "ERR BAD_ARG";
    const old = registry.get(decoded.id);
    if (old === undefined) return "ERR NOT_FOUND";
    const fresh = applyUpdate(old, decoded.fields);
    registry.put(fresh);
    journal.record(old, fresh);
    return `OK UPDATE ${decoded.id}`;
  }

  function remove(tokens) {
    if (tokens.length !== 1) return "ERR SYNTAX";
    if (!registry.has(tokens[0])) return "ERR NOT_FOUND";
    const old = registry.remove(tokens[0]);
    journal.record(old, old);
    return `OK REMOVE ${tokens[0]}`;
  }

  function rollback(tokens) {
    if (tokens.length !== 1) return "ERR SYNTAX";
    const steps = parseInteger(tokens[0], 1, 100);
    if (steps === null) return "ERR BAD_ARG";
    if (steps > journal.size()) return "ERR EMPTY";
    return `OK ROLLBACK ${journal.rollback(registry, steps)}`;
  }

  return { registry, journal, register, update, remove, rollback };
}

module.exports = { createOperationEngine };
