"use strict";

const { toInt, validName } = require("./parser");

function matchPriority(task, value) {
  return task.prio === value;
}

function matchMinDur(task, value) {
  return task.dur >= value;
}

function matchName(task, prefix) {
  if (prefix.length > task.name.length) {
    return false;
  }
  return task.name.slice(0, prefix.length) === prefix;
}

function collect(store, mode, arg) {
  const ids = store.idsSorted();
  const out = [];
  if (mode === "P") {
    const val = toInt(arg);
    if (val === null || val < 1 || val > 9) {
      return null;
    }
    for (const tid of ids) {
      const task = store.get(tid);
      if (task !== null && matchPriority(task, val)) {
        out.push(task);
      }
    }
  } else if (mode === "MIN") {
    const val = toInt(arg);
    if (val === null || val < 0) {
      return null;
    }
    for (const tid of ids) {
      const task = store.get(tid);
      if (task !== null && matchMinDur(task, val)) {
        out.push(task);
      }
    }
  } else if (mode === "NAME") {
    if (!validName(arg)) {
      return null;
    }
    for (const tid of ids) {
      const task = store.get(tid);
      if (task !== null && matchName(task, arg)) {
        out.push(task);
      }
    }
  } else {
    return null;
  }
  return out;
}

function formatRows(rows) {
  const lines = ["Q " + rows.length];
  for (const task of rows) {
    lines.push("T " + task.tid + " " + task.name + " " + task.dur + " " + task.prio + " " + task.fixed);
  }
  return lines;
}

function runQuery(store, args) {
  if (args.length !== 2) {
    return ["ERR E_ARG"];
  }
  const mode = args[0].toUpperCase();
  const rows = collect(store, mode, args[1]);
  if (rows === null) {
    return ["ERR E_ARG"];
  }
  return formatRows(rows);
}

module.exports = { runQuery, collect, formatRows };
