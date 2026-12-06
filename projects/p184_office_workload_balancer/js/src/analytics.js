"use strict";

const store = require("./store");

function summarize(state) {
  let active = 0;
  let done = 0;
  let pending = 0;
  let effort = 0;
  for (const task of state.tasks) {
    if (task.status === "active") {
      active += 1;
      effort += task.effort;
    } else if (task.status === "done") {
      done += 1;
    } else {
      pending += 1;
    }
  }
  let maxLoad = 0;
  for (const emp of state.emps) {
    const load = store.empLoad(state, emp.id);
    if (load > maxLoad) {
      maxLoad = load;
    }
  }
  const mean = active > 0 ? Math.floor(effort / active) : 0;
  return {
    emps: state.emps.length,
    tasks: state.tasks.length,
    active,
    done,
    pending,
    effort,
    mean,
    max: maxLoad,
  };
}

function cmdStats(state, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  const data = summarize(state);
  return [
    "STATS EMP=" +
      String(data.emps) +
      " TASKS=" +
      String(data.tasks) +
      " ACTIVE=" +
      String(data.active) +
      " DONE=" +
      String(data.done) +
      " PENDING=" +
      String(data.pending) +
      " EFFORT=" +
      String(data.effort) +
      " MEAN=" +
      String(data.mean) +
      " MAX=" +
      String(data.max),
  ];
}

module.exports = { summarize, cmdStats };
