"use strict";
// Task entity, invariants and deterministic score.
const STATUS = { 0: "pending", 1: "done" };

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createTask(fields) {
  if (fields.pri < 1 || fields.pri > 5) throw new DomainError("PRI");
  if (fields.start < 0 || fields.start > 1000) throw new DomainError("START");
  if (fields.dur < 1 || fields.dur > 500) throw new DomainError("DUR");
  if (fields.done !== undefined && fields.done !== 0 && fields.done !== 1) throw new DomainError("DONE");
  return {
    taskId: fields.id,
    pri: fields.pri,
    start: fields.start,
    dur: fields.dur,
    done: fields.done || 0
  };
}

function score(task) {
  return (6 - task.pri) * 120 + Math.floor((1000 - task.start) / 10) + Math.floor((500 - task.dur) / 5);
}

function statusName(done) {
  return STATUS[done] || "pending";
}

function overlaps(left, right) {
  return left.start < right.start + right.dur && right.start < left.start + left.dur;
}

function buildTask(fields) {
  if (fields.pri === undefined || fields.start === undefined || fields.dur === undefined) {
    throw new DomainError("FIELDS");
  }
  return createTask(fields);
}

module.exports = { STATUS, DomainError, createTask, buildTask, score, statusName, overlaps };
