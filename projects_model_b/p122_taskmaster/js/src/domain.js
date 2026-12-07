"use strict";

const { LexError, cleanWord, parseUint, requireKeys } = require("./lexer");

const PENDING = "pending";
const DONE = "done";
const STATUSES = [PENDING, DONE];
const MAX_TASKS = 256;

function createTask(taskId, title, pri, duration, slot, status, tag) {
  return { taskId, title, pri, duration, slot, status, tag };
}

function parseStatus(raw) {
  const value = raw.toLowerCase();
  if (!STATUSES.includes(value)) {
    throw new LexError("ARG");
  }
  return value;
}

function buildTask(taskId, args) {
  requireKeys(args, ["title", "pri", "dur", "slot", "tag"], 4);
  return createTask(
    taskId,
    cleanWord(args.title, 32),
    parseUint(args.pri, 1, 5),
    parseUint(args.dur, 1, 1440),
    parseUint(args.slot, 0, 1439),
    PENDING,
    cleanWord(args.tag === undefined ? "general" : args.tag, 16),
  );
}

function applyUpdate(task, args) {
  requireKeys(args, ["title", "pri", "dur", "slot", "tag", "status"], 1);
  const draft = { ...task };
  if (args.title !== undefined) draft.title = cleanWord(args.title, 32);
  if (args.pri !== undefined) draft.pri = parseUint(args.pri, 1, 5);
  if (args.dur !== undefined) draft.duration = parseUint(args.dur, 1, 1440);
  if (args.slot !== undefined) draft.slot = parseUint(args.slot, 0, 1439);
  if (args.tag !== undefined) draft.tag = cleanWord(args.tag, 16);
  if (args.status !== undefined) draft.status = parseStatus(args.status);
  Object.assign(task, draft);
  return Object.keys(args).length;
}

function taskLine(task) {
  return `TASK id=${task.taskId} pri=${task.pri} dur=${task.duration} ` +
    `slot=${task.slot} status=${task.status} tag=${task.tag} title=${task.title}`;
}

function encodeTask(task) {
  return [
    task.taskId, task.pri, task.duration, task.slot,
    task.status, task.tag, task.title,
  ].join("|");
}

function decodeTask(record) {
  const fields = record.split("|");
  if (fields.length !== 7) throw new LexError("SYNTAX");
  return createTask(
    Number(fields[0]), fields[6], Number(fields[1]), Number(fields[2]),
    Number(fields[3]), fields[4], fields[5],
  );
}

module.exports = {
  PENDING, DONE, STATUSES, MAX_TASKS,
  createTask, buildTask, applyUpdate, taskLine, encodeTask, decodeTask,
};
