"use strict";
const { CliError, asInt, requireFields } = require("./lexer");
const { checkDelta, makeStrategy, normalizeArchetype, publicRow } = require("./domain");
function createOperations(registry, journal) {
  function register(fields) {
    requireFields(fields, ["id", "name", "archetype", "games", "wins"]);
    const archetype = normalizeArchetype(fields.archetype);
    const item = makeStrategy(fields.id, fields.name, archetype, asInt(fields.games), asInt(fields.wins));
    if (registry.get(fields.id) !== undefined) throw new CliError("ERR DOMAIN");
    journal.record(registry);
    registry.put(item);
    return [`OK REGISTERED ${fields.id}`];
  }
  function update(fields) {
    requireFields(fields, ["id", "games", "wins"]);
    const item = registry.get(fields.id);
    if (item === undefined) throw new CliError("ERR NOT_FOUND");
    const dg = asInt(fields.games);
    const dw = asInt(fields.wins);
    const [games, wins] = checkDelta(item.games, item.wins, dg, dw);
    const updated = makeStrategy(item.id, item.name, item.archetype, games, wins);
    journal.record(registry);
    registry.put(updated);
    return [`OK UPDATED ${item.id} rate=${updated.rate} games=${games} wins=${wins}`];
  }
  function remove(fields) {
    requireFields(fields, ["id"]);
    if (registry.get(fields.id) === undefined) throw new CliError("ERR NOT_FOUND");
    journal.record(registry);
    registry.remove(fields.id);
    return [`OK REMOVED ${fields.id}`];
  }
  function rollback(fields) {
    requireFields(fields, ["n"]);
    const steps = asInt(fields.n);
    if (steps < 0) throw new CliError("ERR ARG");
    const actual = journal.rollback(registry, steps);
    return [`OK ROLLED_BACK n=${actual} depth=${journal.depth()}`];
  }
  function detail(fields) {
    requireFields(fields, ["id"]);
    const item = registry.get(fields.id);
    if (item === undefined) throw new CliError("ERR NOT_FOUND");
    return [`OK STRATEGY ${publicRow(item)}`];
  }
  return { register, update, remove, rollback, detail };
}
module.exports = { createOperations };
