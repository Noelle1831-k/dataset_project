"use strict";

const { MAX_AGE, MAX_LENGTH, buildRecord, policyOk, validLabel } = require("./domain");
const { intField, makeError, requireKeys } = require("./lexer");

function createOperationEngine(registry, journal) {
  function handleRegister(tokens) {
    requireKeys(tokens, ["id", "service", "upper", "lower", "digits", "symbols", "age"]);
    const ident = tokens.id;
    const service = tokens.service;
    if (!validLabel(ident, 32) || !validLabel(service, 24)) throw makeError("ARG");
    if (registry.hasActive(ident)) throw makeError("EXISTS");
    const upper = intField(tokens, "upper", 0, MAX_LENGTH);
    const lower = intField(tokens, "lower", 0, MAX_LENGTH);
    const digits = intField(tokens, "digits", 0, MAX_LENGTH);
    const symbols = intField(tokens, "symbols", 0, MAX_LENGTH);
    const age = intField(tokens, "age", 0, MAX_AGE);
    const record = buildRecord(ident, service, upper, lower, digits, symbols, age);
    journal.capture("REGISTER", ident, registry.getAny(ident));
    registry.put(record);
    const verdict = policyOk(record) ? "OK" : "FAIL";
    return [`OK REGISTER id=${ident} score=${record.score} status=${record.status} version=1 policy=${verdict}`];
  }

  function handleUpdate(tokens) {
    const optional = ["service", "upper", "lower", "digits", "symbols", "age"];
    requireKeys(tokens, ["id"], optional);
    const ident = tokens.id;
    if (!validLabel(ident, 32)) throw makeError("ARG");
    if (!optional.some((key) => Object.prototype.hasOwnProperty.call(tokens, key))) {
      throw makeError("ARG");
    }
    const old = registry.getActive(ident);
    const service = Object.prototype.hasOwnProperty.call(tokens, "service")
      ? tokens.service : old.service;
    if (!validLabel(service, 24)) throw makeError("ARG");
    const upper = Object.prototype.hasOwnProperty.call(tokens, "upper")
      ? intField(tokens, "upper", 0, MAX_LENGTH) : old.upper;
    const lower = Object.prototype.hasOwnProperty.call(tokens, "lower")
      ? intField(tokens, "lower", 0, MAX_LENGTH) : old.lower;
    const digits = Object.prototype.hasOwnProperty.call(tokens, "digits")
      ? intField(tokens, "digits", 0, MAX_LENGTH) : old.digits;
    const symbols = Object.prototype.hasOwnProperty.call(tokens, "symbols")
      ? intField(tokens, "symbols", 0, MAX_LENGTH) : old.symbols;
    const age = Object.prototype.hasOwnProperty.call(tokens, "age")
      ? intField(tokens, "age", 0, MAX_AGE) : old.age;
    const record = buildRecord(ident, service, upper, lower, digits, symbols, age, old.version + 1);
    journal.capture("UPDATE", ident, old);
    registry.put(record);
    const verdict = policyOk(record) ? "OK" : "FAIL";
    return [`OK UPDATE id=${ident} score=${record.score} status=${record.status} version=${record.version} policy=${verdict}`];
  }

  function handleRemove(tokens) {
    requireKeys(tokens, ["id"]);
    const ident = tokens.id;
    if (!validLabel(ident, 32)) throw makeError("ARG");
    const old = registry.getActive(ident);
    journal.capture("REMOVE", ident, old);
    const archived = Object.assign({}, old, { active: false });
    registry.put(archived);
    return [`OK REMOVE id=${ident}`];
  }

  function handleRollback(tokens) {
    requireKeys(tokens, ["n"]);
    const steps = intField(tokens, "n", 1, 10000);
    if (journal.size() < steps) throw makeError("EMPTY");
    const done = journal.rollback(registry, steps);
    return [`OK ROLLBACK steps=${done}`];
  }

  return { handleRegister, handleUpdate, handleRemove, handleRollback };
}

module.exports = { createOperationEngine };
