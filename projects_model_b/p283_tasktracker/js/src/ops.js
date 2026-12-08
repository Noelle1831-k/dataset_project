"use strict";

const domain = require("./domain");
const { parsePair, parseUint } = require("./lexer");

function createOps(registry, journal) {
  function conflict(candidate, ignoredId) {
    for (const id of Object.keys(registry.tasks)) {
      if (id === ignoredId) {
        continue;
      }
      if (domain.overlaps(candidate, registry.tasks[id])) {
        return true;
      }
    }
    return false;
  }

  function register(words) {
    if (words.length !== 5) {
      return { code: "SYNTAX", text: null };
    }
    const [id, title, rawPriority, rawDuration, rawStart] = words;
    const priority = parseUint(rawPriority, 1, 5);
    const duration = parseUint(rawDuration, 1, 480);
    const start = parseUint(rawStart, 0, 1440);
    const error = priority.code || duration.code || start.code;
    if (error) {
      return { code: error, text: null };
    }
    if (!domain.validAtom(id, 16) || !domain.validAtom(title, 24)) {
      return { code: "SYNTAX", text: null };
    }
    if (start.value + duration.value > 1440) {
      return { code: "RANGE", text: null };
    }
    const task = domain.createTask(id, title, priority.value, duration.value,
      start.value, 0);
    if (Object.prototype.hasOwnProperty.call(registry.tasks, id)) {
      return { code: "DUPLICATE", text: null };
    }
    if (conflict(task, null)) {
      return { code: "CONFLICT", text: null };
    }
    journal.push(registry.snapshot());
    registry.add(task);
    return { code: null, text: "OK REGISTERED " + id };
  }

  function update(id, pairs) {
    if (pairs.length === 0) {
      return { code: "SYNTAX", text: null };
    }
    const current = registry.get(id);
    if (current === undefined) {
      return { code: "NOT_FOUND", text: null };
    }
    const candidate = domain.cloneTask(current);
    const seen = new Set();
    for (const token of pairs) {
      const decoded = parsePair(token);
      if (decoded === null || seen.has(decoded.key)) {
        return { code: "SYNTAX", text: null };
      }
      seen.add(decoded.key);
      let parsed;
      if (decoded.key === "progress") {
        parsed = parseUint(decoded.raw, 0, 100);
        if (!parsed.code) candidate.progress = parsed.value;
      } else if (decoded.key === "priority") {
        parsed = parseUint(decoded.raw, 1, 5);
        if (!parsed.code) candidate.priority = parsed.value;
      } else if (decoded.key === "duration") {
        parsed = parseUint(decoded.raw, 1, 480);
        if (!parsed.code) candidate.duration = parsed.value;
      } else if (decoded.key === "start") {
        parsed = parseUint(decoded.raw, 0, 1440);
        if (!parsed.code) candidate.start = parsed.value;
      } else {
        return { code: "BAD_FIELD", text: null };
      }
      if (parsed.code) {
        return { code: parsed.code, text: null };
      }
    }
    const error = domain.validateTask(candidate);
    if (error) {
      return { code: error, text: null };
    }
    if (domain.taskEnd(candidate) > domain.LIMITS.maxMinute) {
      return { code: "RANGE", text: null };
    }
    if (conflict(candidate, id)) {
      return { code: "CONFLICT", text: null };
    }
    journal.push(registry.snapshot());
    registry.replace(candidate);
    return { code: null, text: "OK UPDATED " + id };
  }

  function remove(id) {
    if (!registry.validIdent(id)) {
      return { code: "SYNTAX", text: null };
    }
    if (registry.get(id) === undefined) {
      return { code: "NOT_FOUND", text: null };
    }
    journal.push(registry.snapshot());
    registry.remove(id);
    return { code: null, text: "OK REMOVED " + id };
  }

  function rollback(amount) {
    if (amount < 1 || amount > 1000) {
      return { code: "RANGE", text: null };
    }
    const state = journal.rollback(amount);
    if (state === null) {
      return { code: "EMPTY", text: null };
    }
    registry.restore(state);
    return { code: null, text: "OK ROLLEDBACK " + amount };
  }

  return { register, update, remove, rollback };
}

module.exports = { createOps };
