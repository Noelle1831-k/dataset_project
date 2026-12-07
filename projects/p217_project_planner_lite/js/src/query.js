"use strict";

const { parseBounded } = require("./parser");
const { DONE } = require("./store");

function taskLine(task, today) {
  return "TASK " + task.tid + " " + task.deadline + " " + task.priority + " " +
    task.effort + " " + task.progress + " " + task.doneDay + " " +
    task.status(today);
}

function activeKey(task) {
  return [task.deadline, -task.priority, task.tid];
}

function compareActive(a, b) {
  if (a.deadline !== b.deadline) {
    return a.deadline - b.deadline;
  }
  if (a.priority !== b.priority) {
    return b.priority - a.priority;
  }
  return a.tid - b.tid;
}

function activeTasks(store) {
  return Array.from(store.tasks.values())
    .filter((task) => task.status(store.today) !== DONE)
    .sort(compareActive);
}

function asList(tasks, today) {
  const lines = ["LIST " + tasks.length];
  for (const task of tasks) {
    lines.push(taskLine(task, today));
  }
  return lines;
}

function reportAll(store) {
  return asList(store.ordered(), store.today);
}

function reportOpen(store) {
  const tasks = Array.from(store.tasks.values())
    .filter((task) => task.status(store.today) === "OPEN")
    .sort(compareActive);
  return asList(tasks, store.today);
}

function reportDone(store) {
  const tasks = store.ordered().filter((task) => task.status(store.today) === DONE);
  return asList(tasks, store.today);
}

function reportOverdue(store) {
  const tasks = Array.from(store.tasks.values())
    .filter((task) => task.status(store.today) === "OVERDUE")
    .sort(compareActive);
  return asList(tasks, store.today);
}

function reportDue(store, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const cutoff = parseBounded(tokens[0], 0, 1000000000);
  if (cutoff === null) {
    return ["ERR RANGE"];
  }
  const tasks = Array.from(store.tasks.values())
    .filter((task) => task.status(store.today) !== DONE && task.deadline <= cutoff)
    .sort(compareActive);
  return asList(tasks, store.today);
}

function reportTask(store, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const tid = parseBounded(tokens[0], 1, 1000000);
  if (tid === null) {
    return ["ERR RANGE"];
  }
  const task = store.get(tid);
  if (task === undefined) {
    return ["ERR NO_TASK"];
  }
  return [taskLine(task, store.today)];
}

module.exports = { taskLine, activeKey, activeTasks, asList, reportAll,
  reportOpen, reportDone, reportOverdue, reportDue, reportTask };
