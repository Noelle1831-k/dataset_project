"use strict";

const { CommandError, checkDay, checkPrio, parseInteger } = require("./parser");

function formatTask(task) {
  const parts = [
    "T",
    task.id,
    task.title,
    String(task.start),
    String(task.dur),
    String(task.prio),
    task.status,
  ];
  return parts.join(" ");
}

function queryDay(store, args) {
  if (args.length < 1 || args.length > 2) {
    throw new CommandError("E_ARG");
  }
  const day = checkDay(parseInteger(args[0]));
  let threshold = 1;
  if (args.length === 2) {
    threshold = checkPrio(parseInteger(args[1]));
  }
  const rows = [];
  let total = 0;
  for (const task of store.dayTasks(day)) {
    if (task.prio < threshold) {
      continue;
    }
    rows.push(formatTask(task));
    total += 1;
  }
  return rows.concat(["N " + String(total)]);
}

module.exports = { formatTask, queryDay };
