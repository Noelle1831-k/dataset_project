"use strict";

const { boundedInt, splitKv, validAtom } = require("./lexer");
const { MAX_REPS, MAX_SCORE, createSkill } = require("./domain");
const { masteryBp } = require("./metrics");

function sameKeys(object, expected) {
  const keys = Object.keys(object);
  if (keys.length !== expected.length) return false;
  return expected.every((key) => Object.prototype.hasOwnProperty.call(object, key));
}

function createOperations(registry, journal) {
  function register(tokens) {
    const kv = splitKv(tokens);
    if (kv === null || !sameKeys(kv, ["id", "name", "sport", "level", "target"])) return ["ERR SYNTAX"];
    const level = boundedInt(kv.level, 1, 5);
    const target = boundedInt(kv.target, 1, 100000);
    if (level === undefined || target === undefined) return ["ERR ARG"];
    if (!["id", "name", "sport"].every((key) => validAtom(kv[key]))) return ["ERR ARG"];
    if (registry.get(kv.id) !== undefined) return ["ERR EXISTS"];
    const record = createSkill(kv.id, kv.name, kv.sport, level, target);
    if (record === null) return ["ERR ARG"];
    journal.record(registry.snapshot());
    registry.add(record);
    return ["OK REGISTERED " + record.sid];
  }

  function log(tokens) {
    const kv = splitKv(tokens);
    if (kv === null || !sameKeys(kv, ["id", "reps", "score"])) return ["ERR SYNTAX"];
    const reps = boundedInt(kv.reps, 1, MAX_REPS);
    const score = boundedInt(kv.score, 0, MAX_SCORE);
    if (reps === undefined || score === undefined) return ["ERR ARG"];
    const record = registry.get(kv.id);
    if (record === undefined) return ["ERR NOT_FOUND"];
    journal.record(registry.snapshot());
    record.reps += reps;
    record.sessions += 1;
    record.best = Math.max(record.best, score);
    record.last = score;
    return ["OK LOGGED " + record.sid + " mastery=" + String(masteryBp(record))];
  }

  function update(tokens) {
    const kv = splitKv(tokens);
    const allowed = ["id", "target", "level"];
    if (kv === null || !Object.prototype.hasOwnProperty.call(kv, "id")) return ["ERR SYNTAX"];
    if (!Object.keys(kv).every((key) => allowed.includes(key))) return ["ERR SYNTAX"];
    if (Object.keys(kv).length === 1) return ["ERR ARG"];
    const hasLevel = Object.prototype.hasOwnProperty.call(kv, "level");
    const hasTarget = Object.prototype.hasOwnProperty.call(kv, "target");
    const level = hasLevel ? boundedInt(kv.level, 1, 5) : 0;
    const target = hasTarget ? boundedInt(kv.target, 1, 100000) : 0;
    if (hasLevel && level === undefined) return ["ERR ARG"];
    if (hasTarget && target === undefined) return ["ERR ARG"];
    const record = registry.get(kv.id);
    if (record === undefined) return ["ERR NOT_FOUND"];
    journal.record(registry.snapshot());
    if (hasLevel) record.level = level;
    if (hasTarget) record.target = target;
    return ["OK UPDATED " + record.sid];
  }

  function remove(tokens) {
    const kv = splitKv(tokens);
    if (kv === null || !sameKeys(kv, ["id"])) return ["ERR SYNTAX"];
    if (registry.get(kv.id) === undefined) return ["ERR NOT_FOUND"];
    journal.record(registry.snapshot());
    registry.remove(kv.id);
    return ["OK REMOVED " + kv.id];
  }

  function rollback(tokens) {
    let steps = 1;
    if (tokens.length > 0) {
      const kv = splitKv(tokens);
      if (kv === null || !sameKeys(kv, ["steps"])) return ["ERR SYNTAX"];
      steps = boundedInt(kv.steps, 1, 1000);
      if (steps === undefined) return ["ERR ARG"];
    }
    const state = journal.undo(steps);
    if (state === null) return ["ERR EMPTY"];
    registry.restore(state);
    return ["OK ROLLBACK " + String(steps)];
  }

  return { register, log, update, remove, rollback };
}

module.exports = { createOperations };
