"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

class OpsError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createEngine(registry, journal) {
  function requireCase(id) {
    const item = registry.get(id);
    if (item === undefined) {
      throw new OpsError("NOTFOUND");
    }
    return item;
  }

  function create(args) {
    if (args.length !== 4) {
      throw new OpsError("SYNTAX");
    }
    const item = domain.buildCase(args[0], args[1], args[2], args[3]);
    if (registry.get(item.id) !== undefined) {
      throw new OpsError("DUP");
    }
    journal.push(registry.snapshot());
    registry.add(item);
    return [`OK CREATE ${item.id} ${item.suite} p=${item.priority} dur=${item.durationMs}`];
  }

  function update(args) {
    if (args.length !== 3) {
      throw new OpsError("SYNTAX");
    }
    const item = requireCase(args[0]);
    const status = domain.decodeStatus(args[1]);
    const durationMs = lexer.decodeInt(args[2], 0, domain.DURATION_MAX);
    journal.push(registry.snapshot());
    item.status = status;
    item.durationMs = durationMs;
    item.attempts += 1;
    return [`OK UPDATE ${item.id} ${item.status} dur=${item.durationMs} attempts=${item.attempts}`];
  }

  function remove(args) {
    if (args.length !== 1) {
      throw new OpsError("SYNTAX");
    }
    const item = requireCase(args[0]);
    journal.push(registry.snapshot());
    registry.remove(item.id);
    return [`OK REMOVE ${item.id} total=${registry.total()}`];
  }

  function rollback(args) {
    if (args.length !== 1) {
      throw new OpsError("SYNTAX");
    }
    const steps = lexer.decodeInt(args[0], 1, domain.JOURNAL_LIMIT);
    if (journal.isEmpty()) {
      throw new OpsError("EMPTY");
    }
    if (steps > journal.length()) {
      throw new OpsError("RANGE");
    }
    registry.restore(journal.rewind(steps));
    return [`OK ROLLBACK ${steps} total=${registry.total()}`];
  }

  return { registry, journal, create, update, remove, rollback };
}

module.exports = { OpsError, createEngine };
