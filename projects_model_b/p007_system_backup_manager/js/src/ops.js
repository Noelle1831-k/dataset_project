"use strict";

const {
  createArchive,
  defaultRatio,
  normalizeMode,
  restoreCost,
  restoreStatus,
  SIZE_MAX,
} = require("./domain");
const { LexError, checkKeys, decodeBounded, requireArg } = require("./lexer");

const REGISTER_KEYS = ["id", "target", "mode", "size", "ratio"];
const UPDATE_KEYS = ["id", "target", "mode", "size", "ratio"];
const REMOVE_KEYS = ["id"];
const RESTORE_KEYS = ["id", "budget"];
const BUDGET_MAX = 999999999;

function createEngine(registry, journal) {
  function register(rawArgs) {
    checkKeys(rawArgs, REGISTER_KEYS);
    const ident = requireArg(rawArgs, "id");
    const target = requireArg(rawArgs, "target");
    const mode = requireArg(rawArgs, "mode");
    const size = decodeBounded(requireArg(rawArgs, "size"), 0, SIZE_MAX);
    let ratio;
    if (Object.prototype.hasOwnProperty.call(rawArgs, "ratio")) {
      ratio = decodeBounded(rawArgs.ratio, 0, 10000);
    }
    const archive = createArchive(ident, target, mode, size, ratio);
    if (registry.has(archive.ident)) {
      throw new LexError("DUP_ID");
    }
    journal.push("REGISTER", registry.snapshot());
    registry.add(archive);
    return "OK REGISTER " + archive.ident + " " + archive.size + " " + archive.ratio;
  }

  function update(rawArgs) {
    checkKeys(rawArgs, UPDATE_KEYS);
    const ident = requireArg(rawArgs, "id");
    const fields = UPDATE_KEYS.filter((key) => key !== "id" &&
      Object.prototype.hasOwnProperty.call(rawArgs, key));
    if (fields.length === 0) {
      throw new LexError("NO_FIELDS");
    }
    const current = registry.get(ident);
    if (current === undefined) {
      throw new LexError("NOT_FOUND");
    }
    const target = rawArgs.target !== undefined ? rawArgs.target : current.target;
    const mode = normalizeMode(rawArgs.mode !== undefined ? rawArgs.mode : current.mode);
    const size = rawArgs.size !== undefined
      ? decodeBounded(rawArgs.size, 0, SIZE_MAX) : current.size;
    let ratio;
    if (rawArgs.ratio !== undefined) {
      ratio = decodeBounded(rawArgs.ratio, 0, 10000);
    } else if (rawArgs.mode !== undefined && mode !== current.mode) {
      ratio = defaultRatio(mode);
    } else {
      ratio = current.ratio;
    }
    const updated = createArchive(ident, target, mode, size, ratio);
    journal.push("UPDATE", registry.snapshot());
    registry.add(updated);
    return "OK UPDATE " + ident + " " + updated.size + " " + updated.ratio;
  }

  function remove(rawArgs) {
    checkKeys(rawArgs, REMOVE_KEYS);
    const ident = requireArg(rawArgs, "id");
    const archive = registry.get(ident);
    if (archive === undefined) {
      throw new LexError("NOT_FOUND");
    }
    journal.push("REMOVE", registry.snapshot());
    registry.remove(ident);
    return "OK REMOVE " + ident + " " + archive.size;
  }

  function restore(rawArgs) {
    checkKeys(rawArgs, RESTORE_KEYS);
    const ident = requireArg(rawArgs, "id");
    const archive = registry.get(ident);
    if (archive === undefined) {
      throw new LexError("NOT_FOUND");
    }
    let budget;
    if (rawArgs.budget !== undefined) {
      budget = decodeBounded(rawArgs.budget, 0, BUDGET_MAX);
    }
    const cost = restoreCost(archive);
    const plan = restoreStatus(cost, budget);
    return "OK RESTORE " + ident + " " + plan.status + " " + cost + " " + plan.remaining;
  }

  function rollback(rawArgs) {
    checkKeys(rawArgs, ["steps"]);
    const steps = decodeBounded(requireArg(rawArgs, "steps"), 1, 1000);
    const remaining = journal.rollback(registry, steps);
    return "OK ROLLBACK " + steps + " " + remaining;
  }

  return { register, update, remove, restore, rollback };
}

module.exports = { createEngine, REGISTER_KEYS, UPDATE_KEYS };
