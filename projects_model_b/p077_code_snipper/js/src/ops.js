"use strict";

const { MAX_ID, applyUpdate, buildSnippet } = require("./domain");
const { CliError, getInt, rejectUnknown, requireFields } = require("./lexer");

function createOperations(registry, journal) {
  function register(fields) {
    rejectUnknown(fields, ["id", "lang", "title", "tags", "lines", "quality"]);
    requireFields(fields, ["id", "lang", "title", "tags", "lines", "quality"]);
    const ident = getInt(fields, "id", 1, MAX_ID);
    if (registry.contains(ident)) throw new CliError("DUP_ID");
    const snippet = buildSnippet(fields, ident);
    journal.record(ident, null);
    registry.put(snippet);
    return `REGISTERED id=${ident} quality=${snippet.quality}`;
  }

  function update(fields) {
    requireFields(fields, ["id"]);
    const ident = getInt(fields, "id", 1, MAX_ID);
    const old = registry.get(ident);
    if (old === undefined) throw new CliError("NOT_FOUND");
    const changes = {};
    for (const key of Object.keys(fields)) {
      if (key !== "id") changes[key] = fields[key];
    }
    if (Object.keys(changes).length === 0) throw new CliError("BAD_ARG");
    const fresh = applyUpdate(old, changes);
    journal.record(ident, old);
    registry.replace(old, fresh);
    return `UPDATED id=${ident} quality=${fresh.quality}`;
  }

  function remove(fields) {
    rejectUnknown(fields, ["id"]);
    requireFields(fields, ["id"]);
    const ident = getInt(fields, "id", 1, MAX_ID);
    const old = registry.get(ident);
    if (old === undefined) throw new CliError("NOT_FOUND");
    journal.record(ident, old);
    registry.remove(ident);
    return `REMOVED id=${ident}`;
  }

  function rollback(fields) {
    rejectUnknown(fields, ["steps"]);
    requireFields(fields, ["steps"]);
    const steps = getInt(fields, "steps", 0, 4096);
    const entries = journal.take(steps);
    if (entries === null) throw new CliError("EMPTY");
    for (const entry of entries) registry.restore(entry.ident, entry.snippet);
    return `ROLLBACK restored=${entries.length}`;
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperations };
