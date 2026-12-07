"use strict";

const {
  coverageLabel, createTerritory, territoryScore, updateEntity,
} = require("./domain");
const {
  LexError, normalizeCode, normalizeRep, parseIntArg,
} = require("./lexer");

const REGISTER_KEYS = ["id", "region", "segment", "product", "quota", "rep",
  "revenue", "customers", "share"];
const UPDATE_KEYS = ["id", "quota", "revenue", "customers", "share", "rep"];
const ROLLBACK_KEYS = ["n"];

function createOperations(registry, journal) {
  function statusLine(verb, id) {
    const entity = registry.get(id);
    const score = territoryScore(entity);
    return `OK ${verb} ID=${id} SCORE=${score} COVERAGE=${coverageLabel(score)}`;
  }

  function register(pairs) {
    const required = ["id", "region", "segment", "product", "quota", "rep"];
    if (!required.every((key) => pairs[key] !== undefined)) throw new LexError("ARG");
    const id = normalizeCode(pairs.id);
    const region = normalizeCode(pairs.region);
    const segment = normalizeCode(pairs.segment);
    const product = normalizeCode(pairs.product);
    const rep = normalizeRep(pairs.rep);
    const quota = parseIntArg(pairs.quota, 0, 1000000000);
    const revenue = parseIntArg(pairs.revenue === undefined ? "0" : pairs.revenue, 0, 1000000000);
    const customers = parseIntArg(pairs.customers === undefined ? "0" : pairs.customers, 0, 1000000000);
    const share = parseIntArg(pairs.share === undefined ? "0" : pairs.share, 0, 10000);
    if (registry.has(id)) throw new LexError("DUP");
    const entity = createTerritory({ id, region, segment, product, quota, rep,
      revenue, customers, share });
    journal.record(registry, "REGISTER", id);
    registry.add(entity);
    return statusLine("REGISTER", id);
  }

  function update(pairs) {
    if (pairs.id === undefined) throw new LexError("ARG");
    const keys = Object.keys(pairs).filter((key) => key !== "id");
    if (keys.length === 0) throw new LexError("ARG");
    const id = normalizeCode(pairs.id);
    const entity = registry.get(id);
    const changes = {};
    for (const key of keys) {
      if (["quota", "revenue", "customers"].includes(key)) {
        changes[key] = parseIntArg(pairs[key], 0, 1000000000);
      } else if (key === "share") {
        changes.share = parseIntArg(pairs.share, 0, 10000);
      } else if (key === "rep") {
        changes.rep = normalizeRep(pairs.rep);
      }
    }
    const updated = updateEntity(entity, changes);
    journal.record(registry, "UPDATE", id);
    registry.replace(updated);
    return statusLine("UPDATE", id);
  }

  function remove(pairs) {
    if (Object.keys(pairs).length !== 1 || pairs.id === undefined) {
      throw new LexError("ARG");
    }
    const id = normalizeCode(pairs.id);
    registry.get(id);
    journal.record(registry, "REMOVE", id);
    registry.remove(id);
    return `OK REMOVE ID=${id}`;
  }

  function rollback(pairs) {
    const steps = parseIntArg(pairs.n === undefined ? "1" : pairs.n, 1, 1000);
    if (!journal.undo(registry, steps)) throw new LexError("EMPTY");
    return `OK ROLLBACK N=${steps}`;
  }

  return {
    register, update, remove, rollback, statusLine,
    historyDepth: () => journal.depth(),
  };
}

module.exports = {
  REGISTER_KEYS, UPDATE_KEYS, ROLLBACK_KEYS, createOperations,
};
