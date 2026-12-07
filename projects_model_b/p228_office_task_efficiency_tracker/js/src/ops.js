"use strict";

// Stateful mutation operations with policy gates and alert emission.

const {
  FOCUS_DEFAULT, STATUS_OPEN, STATUS_DONE, alertFor, categoryOf,
  createTask, addTime, captureTask, focusAvg, taskScore,
} = require("./domain");
const {
  ParseError, MAX_INT, isValidId, optionalInt, rejectUnknown,
  requireField, requireInt,
} = require("./lexer");
const { OP_ADD, OP_LOG, OP_DONE, OP_REMOVE } = require("./journal");

const LOG_MAX_MINUTES = 14400;

function ok(lines) {
  return { ok: true, lines };
}

function fail(code) {
  return { ok: false, lines: [`ERR ${code}`] };
}

function createEngine(registry, journal) {
  function guard() {
    if (registry.isFull() || journal.isFull()) throw new ParseError("STATE");
  }

  function applyAdd(fields) {
    rejectUnknown(fields, ["id", "cat", "est", "due"]);
    const tid = requireField(fields, "id");
    if (!isValidId(tid)) throw new ParseError("ARG");
    const cat = categoryOf(requireField(fields, "cat"));
    if (cat === null) throw new ParseError("ARG");
    const est = requireInt(fields, "est", 0, MAX_INT);
    const due = requireInt(fields, "due", 0, MAX_INT);
    guard();
    if (registry.has(tid)) return fail("DUP");
    const task = createTask(tid, cat, est, due);
    registry.add(task);
    const tick = journal.push(OP_ADD, tid, captureTask(task));
    return ok([`OK ADD id=${tid} seq=${tick}`]);
  }

  function applyLog(fields) {
    rejectUnknown(fields, ["id", "min", "focus"]);
    const tid = requireField(fields, "id");
    if (!isValidId(tid)) throw new ParseError("ARG");
    const minutes = requireInt(fields, "min", 1, LOG_MAX_MINUTES);
    const focus = optionalInt(fields, "focus", 0, 10000, FOCUS_DEFAULT);
    guard();
    const task = registry.get(tid);
    if (task === null) return fail("NOTFOUND");
    if (task.status !== STATUS_OPEN) return fail("STATE");
    const snapshot = captureTask(task);
    addTime(task, minutes, focus);
    journal.push(OP_LOG, tid, snapshot);
    return ok([`OK LOG id=${tid} spent=${task.spent} focus=${focusAvg(task)}`]);
  }

  function applyDone(fields) {
    rejectUnknown(fields, ["id"]);
    const tid = requireField(fields, "id");
    if (!isValidId(tid)) throw new ParseError("ARG");
    guard();
    const task = registry.get(tid);
    if (task === null) return fail("NOTFOUND");
    if (task.status !== STATUS_OPEN) return fail("STATE");
    const snapshot = captureTask(task);
    const tick = journal.push(OP_DONE, tid, snapshot);
    task.status = STATUS_DONE;
    task.doneAt = tick;
    registry.stats.completed += 1;
    const lines = [`OK DONE id=${tid} at=${tick} score=${taskScore(task)}`];
    const alert = alertFor(task);
    if (alert !== null) lines.push(alert);
    return ok(lines);
  }

  function applyRemove(fields) {
    rejectUnknown(fields, ["id"]);
    const tid = requireField(fields, "id");
    if (!isValidId(tid)) throw new ParseError("ARG");
    guard();
    const task = registry.get(tid);
    if (task === null) return fail("NOTFOUND");
    const snapshot = captureTask(task);
    registry.remove(tid);
    journal.push(OP_REMOVE, tid, snapshot);
    return ok([`OK REMOVE id=${tid}`]);
  }

  function applyRollback(fields) {
    rejectUnknown(fields, ["n"]);
    const steps = requireInt(fields, "n", 1, MAX_INT);
    if (journal.size() === 0) return fail("EMPTY");
    if (steps > journal.size()) return fail("RANGE");
    const applied = journal.rollback(registry, steps);
    return ok([`OK ROLLBACK steps=${applied} seq=${journal.clock()}`]);
  }

  return { applyAdd, applyLog, applyDone, applyRemove, applyRollback };
}

module.exports = { LOG_MAX_MINUTES, ok, fail, createEngine };
