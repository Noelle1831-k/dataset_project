"use strict";

// Stateful operation service coordinating registry writes and checkpoints.
const { MUTABLE_FIELDS, applyUpdate, buildRecord, detail } = require("./domain");
const { InputError, parseIntStrict, validName } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function checkSchema(args, required, optional) {
  const accepted = new Set([...required, ...optional]);
  for (const key of Object.keys(args)) {
    if (!accepted.has(key)) {
      throw new InputError("ARG", "unknown-field");
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      throw new InputError("ARG", "missing-field");
    }
  }
}

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(args) {
    const allowed = ["id", "title", "dept", "date", "duration", "attendees",
      "owner", "actions", "decisions"];
    checkSchema(args, ["id", "title", "dept", "date", "duration", "attendees"], allowed);
    const recordId = validName(args.id, 16);
    if (registry.has(recordId)) {
      throw new InputError("DUPLICATE", "existing-id");
    }
    const record = buildRecord(args);
    journal.record(record.id, null);
    registry.put(record);
    return [`OK REGISTER id=${record.id} version=${record.version}`];
  }

  function update(args) {
    checkSchema(args, ["id"], MUTABLE_FIELDS);
    const recordId = validName(args.id, 16);
    const record = registry.get(recordId);
    if (record === undefined) {
      throw new InputError("NOTFOUND", "missing-id");
    }
    const payload = {};
    for (const key of Object.keys(args)) {
      if (key !== "id") {
        payload[key] = args[key];
      }
    }
    const amended = applyUpdate(record, payload);
    journal.record(record.id, record);
    registry.put(amended);
    return [`OK UPDATE id=${amended.id} version=${amended.version}`];
  }

  function remove(args) {
    checkSchema(args, ["id"], []);
    const recordId = validName(args.id, 16);
    const record = registry.get(recordId);
    if (record === undefined) {
      throw new InputError("NOTFOUND", "missing-id");
    }
    journal.record(record.id, record);
    registry.remove(record.id);
    return [`OK REMOVE id=${record.id}`];
  }

  function rollback(args) {
    checkSchema(args, ["id"], ["steps"]);
    const recordId = validName(args.id, 16);
    const steps = parseIntStrict(args.steps === undefined ? "1" : args.steps, 1, 10);
    if (steps > journal.depth(recordId)) {
      throw new InputError("EMPTY", "no-snapshots");
    }
    const snapshots = journal.consume(recordId, steps);
    if (snapshots === null) {
      throw new InputError("EMPTY", "no-snapshots");
    }
    let finalState = null;
    for (const snapshot of snapshots) {
      finalState = snapshot;
      if (snapshot === null) {
        registry.remove(recordId);
      } else {
        registry.put(snapshot);
      }
    }
    if (finalState === null) {
      return [`OK ROLLBACK id=${recordId} state=absent version=0`];
    }
    return [`OK ROLLBACK id=${recordId} version=${finalState.version}`];
  }

  function inspect(args) {
    checkSchema(args, ["id"], []);
    const recordId = validName(args.id, 16);
    const record = registry.get(recordId);
    if (record === undefined) {
      throw new InputError("NOTFOUND", "missing-id");
    }
    return [`OK INSPECT ${detail(record)} journal=${journal.depth(recordId)}`];
  }

  return { registry, journal, register, update, remove, rollback, inspect };
}

module.exports = { createEngine, checkSchema };
