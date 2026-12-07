"use strict";
const { createObservation } = require("./domain");
const { ProtocolError, parseInteger } = require("./lexer");
const MAX_ROLLBACK = 100;

function createOperations(registry, journal) {
  function recordArgs(args) {
    if (args.length !== 4) throw new ProtocolError("SYNTAX");
    return createObservation(args[0], args[1], args[2], args[3]);
  }

  function add(args) {
    const record = recordArgs(args);
    if (registry.get(record.id) !== undefined) throw new ProtocolError("DUPLICATE");
    journal.capture(registry);
    registry.add(record);
    return [`OK ADD id=${record.id} group=${record.group} value=${record.value} tag=${record.tag} revision=${registry.revision()}`];
  }

  function update(args) {
    const record = recordArgs(args);
    if (registry.get(record.id) === undefined) throw new ProtocolError("NOT_FOUND");
    journal.capture(registry);
    registry.update(record);
    return [`OK UPDATE id=${record.id} group=${record.group} value=${record.value} tag=${record.tag} revision=${registry.revision()}`];
  }

  function remove(args) {
    if (args.length !== 1) throw new ProtocolError("SYNTAX");
    const id = parseInteger(args[0], 1, 1000000, "BAD_ID");
    if (registry.get(id) === undefined) throw new ProtocolError("NOT_FOUND");
    journal.capture(registry);
    registry.remove(id);
    return [`OK REMOVE id=${id} revision=${registry.revision()}`];
  }

  function rollback(args) {
    if (args.length > 1) throw new ProtocolError("SYNTAX");
    const steps = args.length ? parseInteger(args[0], 1, MAX_ROLLBACK, "BAD_ARG") : 1;
    const restored = journal.rollback(registry, steps);
    if (restored === 0) throw new ProtocolError("EMPTY_HISTORY");
    return [`OK ROLLBACK restored=${restored} revision=${registry.revision()}`];
  }

  function handle(command, args) {
    if (command === "ADD") return add(args);
    if (command === "UPDATE") return update(args);
    if (command === "REMOVE") return remove(args);
    return rollback(args);
  }

  return { handle };
}

module.exports = { MAX_ROLLBACK, createOperations };
