"use strict";

const { parseInteger } = require("./parser");
const { statusOf } = require("./store");

const MODES = ["ALL", "OPEN", "DONE", "TAG", "WIN"];

function taskRow(task) {
  return ["T", task.id, task.prio, task.dur, task.start, task.deadline, task.progress, statusOf(task), task.tag].join(" ");
}

function selectTasks(store, args) {
  if (args.length === 0) {
    return [false, "ERR ARG"];
  }
  const mode = args[0];
  if (MODES.indexOf(mode) < 0) {
    return [false, "ERR FIELD"];
  }
  const tasks = store.sortedTasks();
  if (mode === "ALL") {
    if (args.length !== 1) {
      return [false, "ERR ARG"];
    }
    return [true, tasks];
  }
  if (mode === "OPEN" || mode === "DONE") {
    if (args.length !== 1) {
      return [false, "ERR ARG"];
    }
    const wanted = mode === "OPEN" ? "open" : "done";
    const picked = [];
    let index = 0;
    while (index < tasks.length) {
      if (statusOf(tasks[index]) === wanted) {
        picked.push(tasks[index]);
      }
      index += 1;
    }
    return [true, picked];
  }
  if (mode === "TAG") {
    if (args.length !== 2) {
      return [false, "ERR ARG"];
    }
    return [true, tasks.filter((task) => task.tag === args[1])];
  }
  if (args.length !== 3) {
    return [false, "ERR ARG"];
  }
  const low = parseInteger(args[1]);
  const high = parseInteger(args[2]);
  if (!low.ok || !high.ok) {
    return [false, "ERR SYNTAX"];
  }
  if (low.value < 0 || high.value > 200000 || low.value >= high.value) {
    return [false, "ERR RANGE"];
  }
  const picked = [];
  for (const task of tasks) {
    if (task.start < high.value && task.deadline > low.value) {
      picked.push(task);
    }
  }
  return [true, picked];
}

module.exports = { MODES, taskRow, selectTasks };
