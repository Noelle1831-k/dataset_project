"use strict";

// Mutation policy, validation flow and threshold-aware operations.

const { protocolError, parseId, parseInteger, requireKeys } = require("./lexer");
const { FIELD_LIMITS, MAX_CYCLES, buildReaction, rebalance, simulate } = require("./domain");

function createOperations(registry, journal) {
  function lookup(ident) {
    const item = registry.get(ident);
    if (item === undefined) {
      throw protocolError("NOT_FOUND");
    }
    return item;
  }

  function define(fields) {
    requireKeys(fields, ["id", "atoms", "temp", "pressure", "catalyst"]);
    const ident = parseId(fields);
    const atoms = parseInteger(fields, "atoms", FIELD_LIMITS.atoms.low,
      FIELD_LIMITS.atoms.high);
    const temp = parseInteger(fields, "temp", FIELD_LIMITS.temp.low,
      FIELD_LIMITS.temp.high);
    const pressure = parseInteger(fields, "pressure", FIELD_LIMITS.pressure.low,
      FIELD_LIMITS.pressure.high);
    const catalyst = parseInteger(fields, "catalyst", FIELD_LIMITS.catalyst.low,
      FIELD_LIMITS.catalyst.high);
    if (registry.contains(ident)) {
      throw protocolError("DUPLICATE");
    }
    const item = buildReaction(ident, atoms, temp, pressure, catalyst);
    journal.record(registry);
    registry.add(item);
    return [`OK DEFINED id=${ident} atoms=${atoms} temp=${temp} pressure=${pressure} catalyst=${catalyst} score=${item.score}`];
  }

  function run(fields) {
    requireKeys(fields, ["id", "cycles"]);
    const ident = parseId(fields);
    const cycles = parseInteger(fields, "cycles", 1, MAX_CYCLES, 1);
    const item = lookup(ident);
    journal.record(registry);
    const result = simulate(item, cycles);
    return [`OK RUN id=${ident} cycles=${cycles} yield=${result.yieldBp} energy=${result.energy} score=${result.score} runs=${item.runs}`];
  }

  function update(fields) {
    requireKeys(fields, ["id", "field", "value"]);
    const ident = parseId(fields);
    const name = fields.field;
    if (name === undefined ||
        !Object.prototype.hasOwnProperty.call(FIELD_LIMITS, name)) {
      throw protocolError("ARG");
    }
    const limits = FIELD_LIMITS[name];
    const value = parseInteger(fields, "value", limits.low, limits.high);
    const item = lookup(ident);
    journal.record(registry);
    if (name === "atoms") {
      item.atoms = value;
    } else if (name === "temp") {
      item.temp = value;
    } else if (name === "pressure") {
      item.pressure = value;
    } else {
      item.catalyst = value;
    }
    item.runs = 0;
    item.lastYield = 0;
    item.lastEnergy = 0;
    item.status = "READY";
    rebalance(item);
    return [`OK UPDATED id=${ident} field=${name} value=${value} score=${item.score}`];
  }

  function remove(fields) {
    requireKeys(fields, ["id"]);
    const ident = parseId(fields);
    lookup(ident);
    journal.record(registry);
    registry.remove(ident);
    return [`OK REMOVED id=${ident}`];
  }

  function rollback(fields) {
    requireKeys(fields, ["steps"]);
    const steps = parseInteger(fields, "steps", 1, 100);
    if (!journal.canRollback(steps)) {
      throw protocolError("STATE");
    }
    const result = journal.rollback(steps);
    registry.restore(result.state);
    return [`OK ROLLBACK steps=${result.popped} rev=${journal.currentRevision()}`];
  }

  return { define, run, update, remove, rollback };
}

module.exports = { createOperations };
