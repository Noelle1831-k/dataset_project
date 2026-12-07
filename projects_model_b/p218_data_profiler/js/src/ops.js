"use strict";

const { MAX_SAMPLES, createDataset, applyAppend, applyReplace } = require("./domain");
const {
  CommandError,
  decodeId,
  decodeInt,
  decodeLabel,
  decodeValue,
  requireKeys,
  rejectUnknown,
} = require("./lexer");

function has(params, key) {
  return Object.prototype.hasOwnProperty.call(params, key);
}

function createOperationEngine(registry, journal) {
  function register(params) {
    rejectUnknown(params, ["id", "name", "group"]);
    requireKeys(params, ["id", "name"]);
    const ident = decodeId(params.id);
    const name = decodeLabel(params.name);
    const group = decodeLabel(params.group || "default");
    if (registry.get(ident)) throw new CommandError("EXISTS");
    journal.record("REGISTER " + ident, registry);
    registry.add(createDataset(ident, name, group));
    return `OK REGISTER id=${ident} name=${name} group=${group}`;
  }

  function update(params) {
    rejectUnknown(params, ["id", "add", "index", "value"]);
    requireKeys(params, ["id"]);
    const ident = decodeId(params.id);
    const dataset = registry.get(ident);
    if (!dataset) throw new CommandError("NOT_FOUND");
    if (has(params, "add") && !has(params, "index") && !has(params, "value")) {
      const value = decodeValue(params.add);
      if (dataset.values.length >= MAX_SAMPLES) throw new CommandError("LIMIT");
      journal.record("UPDATE " + ident, registry);
      applyAppend(dataset, value);
    } else if (has(params, "index") && has(params, "value") && !has(params, "add")) {
      const index = decodeInt(params.index, "index", 1, MAX_SAMPLES);
      const value = decodeValue(params.value);
      if (index > dataset.values.length) throw new CommandError("NOT_FOUND");
      journal.record("UPDATE " + ident, registry);
      applyReplace(dataset, index, value);
    } else {
      throw new CommandError("BAD_ARG");
    }
    const present = dataset.values.filter((value) => value !== null).length;
    return `OK UPDATE id=${ident} count=${dataset.values.length} present=${present}`;
  }

  function remove(params) {
    rejectUnknown(params, ["id"]);
    requireKeys(params, ["id"]);
    const ident = decodeId(params.id);
    if (!registry.get(ident)) throw new CommandError("NOT_FOUND");
    journal.record("REMOVE " + ident, registry);
    registry.remove(ident);
    return `OK REMOVE id=${ident}`;
  }

  function rollback(params) {
    rejectUnknown(params, ["steps"]);
    requireKeys(params, ["steps"]);
    const steps = decodeInt(params.steps, "steps", 1, 2500);
    const restored = journal.undo(steps, registry);
    return `OK ROLLBACK steps=${steps} restored=${restored}`;
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperationEngine };
