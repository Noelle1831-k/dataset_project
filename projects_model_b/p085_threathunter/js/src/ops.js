"use strict";

const {
  InputError, bounded, decodeId, decodeInt, ensureKnown, parseArgs, requireArg,
} = require("./lexer");
const { applyUpdate, makeRecord, riskScore } = require("./domain");

const REGISTER_KEYS = new Set(["id", "severity", "confidence", "status", "source", "host"]);
const UPDATE_KEYS = REGISTER_KEYS;
const REMOVE_KEYS = new Set(["id"]);
const ROLLBACK_KEYS = new Set(["steps"]);

function createOperationEngine(registry, journal) {
  function register(tokens) {
    const args = parseArgs(tokens);
    ensureKnown(args, REGISTER_KEYS);
    const record = makeRecord(
      requireArg(args, "id"),
      requireArg(args, "severity"),
      requireArg(args, "confidence"),
      args.status === undefined ? "OPEN" : args.status,
      requireArg(args, "source"),
      requireArg(args, "host"),
    );
    if (!registry.add(record)) {
      throw new InputError("DUP_ID");
    }
    journal.push(record.id, null);
    return `OK REGISTER id=${record.id} risk=${riskScore(record)} ` +
      `status=${record.status} total=${registry.size()}`;
  }

  function update(tokens) {
    const args = parseArgs(tokens);
    ensureKnown(args, UPDATE_KEYS);
    const recordId = decodeId(requireArg(args, "id"));
    const record = registry.get(recordId);
    if (record === undefined) {
      throw new InputError("NOT_FOUND");
    }
    const changes = {};
    for (const key of Object.keys(args)) {
      if (key !== "id") {
        changes[key] = args[key];
      }
    }
    if (Object.keys(changes).length === 0) {
      throw new InputError("BAD_ARG");
    }
    const updated = applyUpdate(record, changes);
    journal.push(recordId, record);
    registry.put(updated);
    return `OK UPDATE id=${recordId} risk=${riskScore(updated)} ` +
      `status=${updated.status} total=${registry.size()}`;
  }

  function remove(tokens) {
    const args = parseArgs(tokens);
    ensureKnown(args, REMOVE_KEYS);
    const recordId = decodeId(requireArg(args, "id"));
    const record = registry.get(recordId);
    if (record === undefined) {
      throw new InputError("NOT_FOUND");
    }
    journal.push(recordId, record);
    registry.discard(recordId);
    return `OK REMOVE id=${recordId} total=${registry.size()}`;
  }

  function rollback(tokens) {
    const args = parseArgs(tokens);
    ensureKnown(args, ROLLBACK_KEYS);
    const rawSteps = args.steps === undefined ? "1" : args.steps;
    const steps = bounded(decodeInt(rawSteps), 1, 100);
    if (journal.isEmpty() || steps > journal.size()) {
      throw new InputError("EMPTY");
    }
    journal.rollback(registry, steps);
    return `OK ROLLBACK steps=${steps} total=${registry.size()}`;
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperationEngine };
