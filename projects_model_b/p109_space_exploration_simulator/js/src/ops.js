"use strict";

const { FIELD_LIMITS, KINDS, applyUpgrade, createPlanet, resolveStatus } =
  require("./domain");
const { parseIdentifier, parseInteger, resolveChoice } = require("./lexer");

function createOperations(registry, journal) {
  function register(tokens) {
    if (tokens.length !== 6) return "ERR ARG";
    const pid = parseIdentifier(tokens[1]);
    if (pid === null) return "ERR SYNTAX";
    const kind = resolveChoice(tokens[2], KINDS);
    if (kind === null) return "ERR SYNTAX";
    const values = [];
    for (let index = 3; index < 6; index += 1) {
      const parsed = parseInteger(tokens[index], 0, 100);
      if (!parsed.ok) return "ERR " + parsed.error;
      values.push(parsed.value);
    }
    if (registry.find(pid) !== undefined) return "ERR EXISTS";
    const planet = createPlanet(pid, kind, values[0], values[1], values[2]);
    if (!registry.add(planet)) return "ERR CAPACITY";
    journal.record(registry);
    return "OK REGISTER " + pid + " " + resolveStatus(planet);
  }

  function upgrade(tokens) {
    if (tokens.length !== 4) return "ERR ARG";
    const pid = parseIdentifier(tokens[1]);
    if (pid === null) return "ERR SYNTAX";
    const field = tokens[2];
    if (!Object.prototype.hasOwnProperty.call(FIELD_LIMITS, field)) {
      return "ERR SYNTAX";
    }
    const parsed = parseInteger(tokens[3], 1, 20);
    if (!parsed.ok) return "ERR " + parsed.error;
    const planet = registry.find(pid);
    if (planet === undefined) return "ERR NOT_FOUND";
    const proposed = applyUpgrade(planet, field, parsed.value);
    if (proposed === null) return "ERR RANGE";
    planet[field] = proposed;
    journal.record(registry);
    return "OK UPGRADE " + pid + " " + field + " " + proposed + " "
      + resolveStatus(planet);
  }

  function remove(tokens) {
    if (tokens.length !== 2) return "ERR ARG";
    const pid = parseIdentifier(tokens[1]);
    if (pid === null) return "ERR SYNTAX";
    if (!registry.remove(pid)) return "ERR NOT_FOUND";
    journal.record(registry);
    return "OK REMOVE " + pid;
  }

  function rollback(tokens) {
    if (tokens.length !== 2) return "ERR ARG";
    const parsed = parseInteger(tokens[1], 1, 1000);
    if (!parsed.ok) return "ERR " + parsed.error;
    const restored = journal.rollback(parsed.value, registry);
    if (restored === null) return "ERR HISTORY";
    return "OK ROLLBACK " + parsed.value + " " + restored;
  }

  return { register, upgrade, remove, rollback };
}

module.exports = { createOperations };
