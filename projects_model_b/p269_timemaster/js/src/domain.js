"use strict";

const PENDING = "pending";
const ACTIVE = "active";
const DONE = "done";
const NO_DEADLINE = 10001;

function isAsciiAlpha(ch) {
  const code = ch.charCodeAt(0);
  return (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
}

function idIsValid(value) {
  if (value.length < 1 || value.length > 16 || !isAsciiAlpha(value[0])) {
    return false;
  }
  for (let index = 0; index < value.length; index += 1) {
    const ch = value[index];
    const code = ch.charCodeAt(0);
    const alpha = isAsciiAlpha(ch);
    const digit = code >= 48 && code <= 57;
    if (!alpha && !digit && ch !== "_" && ch !== "-") return false;
  }
  return true;
}

function nameIsValid(value) {
  if (value.length < 1 || value.length > 24) return false;
  for (let index = 0; index < value.length; index += 1) {
    const code = value.charCodeAt(index);
    if (code < 33 || code > 126) return false;
  }
  return true;
}

function createTask(tid, name, duration, priority, deadline, seq) {
  const valid = idIsValid(tid) && nameIsValid(name);
  const ranges = duration >= 1 && duration <= 600 &&
    priority >= 1 && priority <= 9 && deadline >= 0 && deadline <= 10000;
  if (!valid || !ranges) throw new Error("ARG");
  return { tid, name, duration, priority, deadline, progress: 0, seq };
}

function taskStatus(task) {
  if (task.progress >= task.duration) return DONE;
  if (task.progress > 0) return ACTIVE;
  return PENDING;
}

function taskScore(task) {
  const worked = Math.min(task.progress, task.duration);
  const ratioBp = Math.floor(worked * 10000 / task.duration);
  return task.priority * 1000 + Math.floor(ratioBp / 10);
}

function effectiveDeadline(task) {
  return task.deadline === 0 ? NO_DEADLINE : task.deadline;
}

function copyTask(task) {
  return {
    tid: task.tid, name: task.name, duration: task.duration,
    priority: task.priority, deadline: task.deadline,
    progress: task.progress, seq: task.seq,
  };
}

module.exports = {
  PENDING, ACTIVE, DONE, NO_DEADLINE, idIsValid, nameIsValid,
  createTask, taskStatus, taskScore, effectiveDeadline, copyTask,
};
