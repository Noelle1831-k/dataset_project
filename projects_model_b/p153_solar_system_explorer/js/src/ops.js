"use strict";

const { CliError, parseInteger, rejectUnknown, requireArg } = require("./lexer");
const { ROOT, applyField, copyEntity, makeEntity } = require("./domain");
const { entityLine } = require("./metrics");

function createOperations(registry, journal) {
  function checkParent(entity, previousParent) {
    if (entity.kind === "star") {
      if (entity.parent !== ROOT) {
        throw new CliError("ERR CONSTRAINT");
      }
      return;
    }
    if (entity.parent === ROOT) {
      throw new CliError("ERR CONSTRAINT");
    }
    if (!registry.contains(entity.parent)) {
      throw new CliError("ERR CONSTRAINT");
    }
    if (entity.parent === entity.ident) {
      throw new CliError("ERR CONSTRAINT");
    }
    if (previousParent !== undefined && entity.parent !== previousParent) {
      if (registry.isDescendant(entity.parent, entity.ident)) {
        throw new CliError("ERR CONSTRAINT");
      }
    }
  }

  function register(args) {
    rejectUnknown(args, ["id", "name", "kind", "parent", "orbit_km", "radius_km", "period_days"]);
    const entity = makeEntity(args, 0);
    if (registry.contains(entity.ident)) {
      throw new CliError("ERR EXISTS");
    }
    checkParent(entity, undefined);
    registry.add(entity);
    journal.recordAdd(entity);
    return "OK REGISTER id=" + entity.ident;
  }

  function update(args) {
    rejectUnknown(args, ["id", "field", "value"]);
    const ident = requireArg(args, "id");
    const field = requireArg(args, "field");
    const value = requireArg(args, "value");
    const before = registry.find(ident);
    if (before === undefined) {
      throw new CliError("ERR NOT_FOUND");
    }
    const after = copyEntity(before);
    applyField(after, field, value);
    checkParent(after, before.parent);
    journal.recordUpdate(before, after);
    registry.replace(after);
    return "OK UPDATE id=" + ident + " field=" + field + " value=" + value;
  }

  function remove(args) {
    rejectUnknown(args, ["id"]);
    const ident = requireArg(args, "id");
    const entity = registry.find(ident);
    if (entity === undefined) {
      throw new CliError("ERR NOT_FOUND");
    }
    if (registry.childCount(ident) > 0) {
      throw new CliError("ERR CONSTRAINT");
    }
    journal.recordRemove(entity);
    registry.remove(ident);
    return "OK REMOVE id=" + ident;
  }

  function inspect(args) {
    rejectUnknown(args, ["id"]);
    const ident = requireArg(args, "id");
    const entity = registry.find(ident);
    if (entity === undefined) {
      throw new CliError("ERR NOT_FOUND");
    }
    return entityLine(entity, registry.childCount(ident), "ENTITY");
  }

  function rollback(args) {
    rejectUnknown(args, ["steps"]);
    const steps = parseInteger(requireArg(args, "steps"), 1, 1024);
    if (steps > journal.size()) {
      throw new CliError("ERR RANGE");
    }
    const restored = journal.rollback(registry, steps);
    return "OK ROLLBACK steps=" + steps + " restored=" + restored;
  }

  return { register, update, remove, inspect, rollback };
}

module.exports = { createOperations };
