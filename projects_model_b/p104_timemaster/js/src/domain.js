"use strict";

const STATES = ["pending", "done", "skipped"];
const FIELD_LIMITS = {
  day: [0, 6],
  start: [0, 1439],
  dur: [1, 720],
  pri: [1, 5],
};
const CAPACITY_PER_DAY = 480;
const OVERLOAD_LIMIT = 600;

function createTask(tid, day, start, dur, pri, state) {
  return {
    tid: tid,
    day: day,
    start: start,
    dur: dur,
    pri: pri,
    state: state === undefined ? "pending" : state,
  };
}

function taskEnd(task) {
  return task.start + task.dur;
}

function taskSnapshot(task) {
  return {
    tid: task.tid,
    day: task.day,
    start: task.start,
    dur: task.dur,
    pri: task.pri,
    state: task.state,
  };
}

function taskFromSnapshot(snapshot) {
  return createTask(snapshot.tid, snapshot.day, snapshot.start,
    snapshot.dur, snapshot.pri, snapshot.state);
}

function copyTask(task) {
  return createTask(task.tid, task.day, task.start, task.dur, task.pri, task.state);
}

function inRange(value, lo, hi) {
  return value >= lo && value <= hi;
}

function rangeOk(field, value) {
  const bounds = FIELD_LIMITS[field];
  return bounds !== undefined && inRange(value, bounds[0], bounds[1]);
}

function validState(token) {
  return STATES.indexOf(token) >= 0;
}

function overlaps(a, b) {
  return a.day === b.day && a.start < taskEnd(b) && b.start < taskEnd(a);
}

module.exports = {
  STATES,
  FIELD_LIMITS,
  CAPACITY_PER_DAY,
  OVERLOAD_LIMIT,
  createTask,
  taskEnd,
  taskSnapshot,
  taskFromSnapshot,
  copyTask,
  inRange,
  rangeOk,
  validState,
  overlaps,
};
