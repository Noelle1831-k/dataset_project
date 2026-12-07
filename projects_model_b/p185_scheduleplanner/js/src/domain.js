"use strict";

const { ProtocolError, decodeInt, validName } = require("./lexer");

const PRIORITY_MIN = 1;
const PRIORITY_MAX = 5;
const EFFORT_MIN = 1;
const EFFORT_MAX = 600;
const DEADLINE_MIN = 1;
const DEADLINE_MAX = 30;

function computeScore(task) {
  const bonus = Math.min(task.effort, 120);
  return task.priority * 1000 + (31 - task.deadline) * 50 + bonus;
}

function checkRange(value, low, high) {
  if (value < low || value > high) {
    throw new ProtocolError("DOMAIN");
  }
}

function checkName(value) {
  if (!validName(value)) {
    throw new ProtocolError("TYPE");
  }
}

function makeTask(taskId, priority, effort, deadline, category) {
  checkName(taskId);
  checkName(category);
  checkRange(priority, PRIORITY_MIN, PRIORITY_MAX);
  checkRange(effort, EFFORT_MIN, EFFORT_MAX);
  checkRange(deadline, DEADLINE_MIN, DEADLINE_MAX);
  return { taskId, priority, effort, deadline, category };
}

function taskFromArgs(args) {
  return makeTask(
    args.id,
    decodeInt(args, "priority", true),
    decodeInt(args, "effort", true),
    decodeInt(args, "deadline", true),
    args.category
  );
}

function changedTask(task, args) {
  const priority = Object.hasOwn(args, "priority")
    ? decodeInt(args, "priority") : task.priority;
  const effort = Object.hasOwn(args, "effort")
    ? decodeInt(args, "effort") : task.effort;
  const deadline = Object.hasOwn(args, "deadline")
    ? decodeInt(args, "deadline") : task.deadline;
  const category = Object.hasOwn(args, "category") ? args.category : task.category;
  return makeTask(task.taskId, priority, effort, deadline, category);
}

module.exports = { computeScore, makeTask, taskFromArgs, changedTask, checkName };
