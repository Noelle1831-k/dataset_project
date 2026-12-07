"use strict";

const { applyUpdate, makeReceipt } = require("./domain");
const { checkFields, parseIntStrict, validateId, InputError } = require("./lexer");

function createOps(registry, journal) {
  return {
    register(fields) {
      const receipt = makeReceipt(fields);
      if (registry.has(receipt.id)) {
        throw new InputError("EXISTS");
      }
      journal.record(registry);
      registry.add(receipt);
      return "OK REGISTER " + receipt.id;
    },
    update(fields) {
      if (fields.id === undefined) {
        throw new InputError("BAD_ARG");
      }
      const identifier = validateId(fields.id);
      const base = registry.get(identifier);
      if (base === undefined) {
        throw new InputError("NOT_FOUND");
      }
      const updated = applyUpdate(base, fields);
      journal.record(registry);
      registry.replace(updated);
      return "OK UPDATE " + identifier;
    },
    remove(fields) {
      checkFields(fields, ["id"], ["id"]);
      const identifier = validateId(fields.id);
      if (!registry.has(identifier)) {
        throw new InputError("NOT_FOUND");
      }
      journal.record(registry);
      registry.remove(identifier);
      return "OK REMOVE " + identifier;
    },
    inspect(fields) {
      checkFields(fields, ["id"], ["id"]);
      const identifier = validateId(fields.id);
      const receipt = registry.get(identifier);
      if (receipt === undefined) {
        throw new InputError("NOT_FOUND");
      }
      return receipt;
    },
    rollback(fields) {
      checkFields(fields, ["steps"], ["steps"]);
      const steps = parseIntStrict(fields.steps, 0, 10000);
      if (!journal.rollback(registry, steps)) {
        throw new InputError("EMPTY");
      }
      return "OK ROLLBACK " + String(steps);
    },
  };
}

module.exports = { createOps };
