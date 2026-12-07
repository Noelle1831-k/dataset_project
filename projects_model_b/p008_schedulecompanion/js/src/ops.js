"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function outcome(ok, code, lines) {
  return { ok, code: code || "", lines: lines || [] };
}

function decodeFields(values, required, optional) {
  const fields = {};
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(values, key)) {
      return { fields: null, error: "missing " + key };
    }
  }
  for (const key of required.concat(optional)) {
    if (!Object.prototype.hasOwnProperty.call(values, key)) {
      continue;
    }
    let decoded;
    if (key === "id") {
      decoded = lexer.parseWord(values[key], "id", domain.LIMITS.idMax);
    } else if (key === "tag") {
      decoded = lexer.parseWord(values[key], "tag", domain.LIMITS.tagMax);
    } else if (key === "pri") {
      decoded = lexer.parseInteger(values[key], domain.LIMITS.priMin, domain.LIMITS.priMax, "pri");
    } else if (key === "dur") {
      decoded = lexer.parseInteger(values[key], domain.LIMITS.durMin, domain.LIMITS.durMax, "dur");
    } else {
      decoded = lexer.parseInteger(values[key], domain.LIMITS.dueMin, domain.LIMITS.dueMax, "due");
    }
    if (!decoded.ok) {
      return { fields: null, error: decoded.error };
    }
    fields[key] = decoded.value;
  }
  return { fields, error: "" };
}

function createEngine(registry, journal) {
  let revision = 1;
  let alerts = 0;

  function mutate() {
    journal.record(registry.snapshot(), revision);
    revision += 1;
  }

  function add(values) {
    const decoded = decodeFields(values, ["id", "pri", "dur", "due", "tag"], []);
    if (!decoded.fields) {
      return outcome(false, "BAD_ARG " + decoded.error);
    }
    const task = domain.createTask(decoded.fields.id, decoded.fields.pri,
      decoded.fields.dur, decoded.fields.due, decoded.fields.tag);
    const detail = domain.checkInvariants(task);
    if (detail !== "") {
      return outcome(false, "BAD_ARG " + detail);
    }
    if (registry.has(task.tid)) {
      return outcome(false, "DUPLICATE " + task.tid);
    }
    mutate();
    registry.insert(task);
    if (domain.taskBand(task) === domain.BANDS.now) {
      alerts += 1;
    }
    return outcome(true, "", ["OK ADD " + task.tid + " score=" + domain.taskScore(task)]);
  }

  function update(values) {
    const decoded = decodeFields(values, ["id"], ["pri", "dur", "due", "tag"]);
    if (!decoded.fields) {
      return outcome(false, "BAD_ARG " + decoded.error);
    }
    const tid = decoded.fields.id;
    delete decoded.fields.id;
    if (Object.keys(decoded.fields).length === 0) {
      return outcome(false, "BAD_ARG empty");
    }
    const previous = registry.get(tid);
    if (previous === undefined) {
      return outcome(false, "NOT_FOUND " + tid);
    }
    const merged = domain.createTask(tid,
      decoded.fields.pri === undefined ? previous.pri : decoded.fields.pri,
      decoded.fields.dur === undefined ? previous.dur : decoded.fields.dur,
      decoded.fields.due === undefined ? previous.due : decoded.fields.due,
      decoded.fields.tag === undefined ? previous.tag : decoded.fields.tag);
    const detail = domain.checkInvariants(merged);
    if (detail !== "") {
      return outcome(false, "BAD_ARG " + detail);
    }
    mutate();
    registry.replace(merged);
    return outcome(true, "", ["OK UPDATE " + tid + " score=" + domain.taskScore(merged)]);
  }

  function remove(values) {
    const decoded = decodeFields(values, ["id"], []);
    if (!decoded.fields) {
      return outcome(false, "BAD_ARG " + decoded.error);
    }
    const tid = decoded.fields.id;
    if (!registry.has(tid)) {
      return outcome(false, "NOT_FOUND " + tid);
    }
    mutate();
    registry.remove(tid);
    return outcome(true, "", ["OK REMOVE " + tid + " remaining=" + registry.size()]);
  }

  function plan(values) {
    const decoded = lexer.parseInteger(values.budget, 5, 2400, "budget");
    if (!decoded.ok) {
      return outcome(false, "BAD_ARG " + decoded.error);
    }
    const budget = decoded.value;
    let remaining = budget;
    let used = 0;
    let skipped = 0;
    let start = 0;
    const lines = [];
    const ranked = registry.allTasks().slice().sort(domain.compareTasks);
    for (const task of ranked) {
      if (task.dur > remaining) {
        skipped += 1;
        continue;
      }
      lines.push("SLOT " + task.tid + " start=" + start + " end=" + (start + task.dur)
        + " pri=" + task.pri);
      start += task.dur;
      used += task.dur;
      remaining -= task.dur;
    }
    const util = Math.floor((used * 10000) / budget);
    const header = "PLAN budget=" + budget + " used=" + used + " skipped=" + skipped
      + " util=" + util;
    return outcome(true, "", [header].concat(lines, ["END used=" + used]));
  }

  function rollback(values) {
    const decoded = lexer.parseInteger(values.steps, 1, journal.limit, "steps");
    if (!decoded.ok) {
      return outcome(false, "BAD_ARG " + decoded.error);
    }
    const restored = journal.rollback(decoded.value);
    if (restored === null) {
      return outcome(false, "ROLLBACK_RANGE steps=" + decoded.value + " avail=" + journal.depth());
    }
    registry.restore(restored.tasks);
    revision = restored.revision;
    return outcome(true, "", ["OK ROLLBACK " + decoded.value + " rev=" + revision]);
  }

  return {
    registry,
    journal,
    add,
    update,
    remove,
    plan,
    rollback,
    getRevision: () => revision,
    getAlerts: () => alerts,
  };
}

module.exports = { createEngine, decodeFields, outcome };
