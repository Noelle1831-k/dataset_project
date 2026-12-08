"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function createOperations(registry, journal) {
  function index(fields) {
    lexer.requireOnly(fields, ["id", "name", "size", "hash", "path"]);
    const record = domain.createRecord(fields);
    if (registry.contains(record.id)) throw new lexer.ProtocolError("ERR DUPLICATE");
    if (registry.count() >= domain.MAX_ACTIVE) throw new lexer.ProtocolError("ERR RANGE");
    journal.record("INDEX", registry.snapshot());
    registry.add(record);
    return [`OK INDEX id=${record.id} active=${registry.count()}`];
  }

  function update(fields) {
    lexer.requireOnly(fields, ["id", "name", "size", "hash", "path"]);
    if (fields.id === undefined) throw new lexer.ProtocolError("ERR ARG");
    const id = domain.validId(fields.id);
    const mutable = ["name", "size", "hash", "path"];
    if (!mutable.some((key) => fields[key] !== undefined)) throw new lexer.ProtocolError("ERR ARG");
    if (!registry.contains(id)) throw new lexer.ProtocolError("ERR NOT_FOUND");
    const replacement = domain.updateRecord(registry.get(id), fields);
    journal.record("UPDATE", registry.snapshot());
    registry.replace(replacement);
    return [`OK UPDATE id=${id} active=${registry.count()}`];
  }

  function remove(fields) {
    lexer.requireOnly(fields, ["id"]);
    if (fields.id === undefined) throw new lexer.ProtocolError("ERR ARG");
    const id = domain.validId(fields.id);
    if (!registry.contains(id)) throw new lexer.ProtocolError("ERR NOT_FOUND");
    journal.record("REMOVE", registry.snapshot());
    registry.remove(id);
    return [`OK REMOVE id=${id} active=${registry.count()}`];
  }

  function rollback(fields) {
    lexer.requireOnly(fields, ["steps"]);
    if (fields.steps === undefined) throw new lexer.ProtocolError("ERR ARG");
    const steps = lexer.parseUint(fields.steps, 0, domain.MAX_ROLLBACK);
    if (steps > 0 && journal.empty()) throw new lexer.ProtocolError("ERR EMPTY");
    const applied = journal.rollback(steps, registry.restore);
    return [`OK ROLLBACK applied=${applied} active=${registry.count()} history=${journal.size()}`];
  }

  function apply(command, fields) {
    if (command === "INDEX") return index(fields);
    if (command === "UPDATE") return update(fields);
    if (command === "REMOVE") return remove(fields);
    if (command === "ROLLBACK") return rollback(fields);
    throw new lexer.ProtocolError("ERR SYNTAX");
  }

  return { apply, registry, journal };
}

module.exports = { createOperations };
