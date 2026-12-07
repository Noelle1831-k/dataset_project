"use strict";

const { parseIntValue, parsePairs } = require("./lexer");
const {
  TRACK_FIELDS, UPDATE_FIELDS, makeTrend, changeTrend, score,
} = require("./domain");

function failure(code) {
  return { ok: false, lines: ["ERR " + code], stop: false };
}

function createOps(registry, journal) {
  function track(tokens) {
    const decoded = parsePairs(tokens, TRACK_FIELDS);
    if (!decoded.ok) return failure(decoded.code);
    const result = makeTrend(decoded.pairs);
    if (!result.ok) return failure(result.code);
    const error = registry.add(result.entity);
    if (error) return failure(error);
    journal.recordAdd(result.entity.id);
    return {
      ok: true, stop: false,
      lines: ["OK TRACKED id=" + result.entity.id + " score=" + score(result.entity)],
    };
  }

  function update(tokens) {
    const decoded = parsePairs(tokens, UPDATE_FIELDS);
    if (!decoded.ok) return failure(decoded.code);
    if (!Object.prototype.hasOwnProperty.call(decoded.pairs, "id")) return failure("ARG");
    const entity = registry.get(decoded.pairs.id);
    if (entity === undefined) return failure("NOT_FOUND");
    if (Object.keys(decoded.pairs).length === 1) return failure("ARG");
    const result = changeTrend(entity, decoded.pairs);
    if (!result.ok) return failure(result.code);
    journal.recordBefore(entity);
    registry.put(result.entity);
    return {
      ok: true, stop: false,
      lines: ["OK UPDATED id=" + entity.id + " score=" + score(result.entity)],
    };
  }

  function remove(tokens) {
    const decoded = parsePairs(tokens, ["id"]);
    if (!decoded.ok) return failure(decoded.code);
    if (!Object.prototype.hasOwnProperty.call(decoded.pairs, "id")) return failure("ARG");
    const entity = registry.remove(decoded.pairs.id);
    if (entity === undefined) return failure("NOT_FOUND");
    journal.recordBefore(entity);
    return { ok: true, stop: false, lines: ["OK REMOVED id=" + entity.id] };
  }

  function rollback(tokens) {
    const decoded = parsePairs(tokens, ["steps"]);
    if (!decoded.ok) return failure(decoded.code);
    let steps = 1;
    if (Object.prototype.hasOwnProperty.call(decoded.pairs, "steps")) {
      const parsed = parseIntValue(decoded.pairs.steps, 1, 50);
      if (!parsed.ok) return failure(parsed.code);
      steps = parsed.value;
    }
    if (journal.size() === 0) return failure("EMPTY");
    const applied = journal.rollback(registry, steps);
    return {
      ok: true, stop: false,
      lines: ["OK ROLLBACK applied=" + applied + " size=" + registry.count()],
    };
  }

  return { track, update, remove, rollback };
}

module.exports = { createOps };
