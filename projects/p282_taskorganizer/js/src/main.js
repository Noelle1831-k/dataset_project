"use strict";

const fs = require("fs");

const { statsLines } = require("./analytics");
const { Journal } = require("./history");
const { handleAdd, handleDelete, handleProgress, handleUpdate } = require("./mutations");
const { parseInteger, splitLine } = require("./parser");
const { selectTasks, taskRow } = require("./query");
const { planSlots, rankTasks, scoreOf } = require("./ranking");
const { Store } = require("./store");

function runUndo(store, journal) {
  const id = journal.undo(store);
  if (id === null) {
    return ["ERR UNDERFLOW"];
  }
  return ["OK UNDO " + id];
}

function runList(store, args) {
  const result = selectTasks(store, args);
  if (!result[0]) {
    return [result[1]];
  }
  const picked = result[1];
  const lines = ["COUNT " + picked.length];
  for (const task of picked) {
    lines.push(taskRow(task));
  }
  return lines;
}

function runRank(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const limit = parseInteger(args[0]);
  if (!limit.ok) {
    return ["ERR SYNTAX"];
  }
  if (limit.value < 1 || limit.value > 100) {
    return ["ERR RANGE"];
  }
  const ordered = rankTasks(store, limit.value);
  const lines = ["COUNT " + ordered.length];
  let position = 1;
  for (const task of ordered) {
    lines.push(position + " " + task.id + " " + scoreOf(task));
    position += 1;
  }
  return lines;
}

function runPlan(store, args) {
  if (args.length !== 0) {
    return ["ERR ARG"];
  }
  const plan = planSlots(store);
  const lines = ["PLAN " + plan.length];
  for (const entry of plan) {
    lines.push(entry.join(" "));
  }
  return lines;
}

function dispatch(store, journal, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "ADD") {
    return [handleAdd(store, journal, args)[1]];
  }
  if (command === "UPD") {
    return [handleUpdate(store, journal, args)[1]];
  }
  if (command === "PROG") {
    return [handleProgress(store, journal, args)[1]];
  }
  if (command === "DEL") {
    return [handleDelete(store, journal, args)[1]];
  }
  if (command === "UNDO") {
    return args.length === 0 ? runUndo(store, journal) : ["ERR ARG"];
  }
  if (command === "LIST") {
    return runList(store, args);
  }
  if (command === "RANK") {
    return runRank(store, args);
  }
  if (command === "PLAN") {
    return runPlan(store, args);
  }
  if (command === "STATS") {
    return args.length === 0 ? statsLines(store) : ["ERR ARG"];
  }
  return ["ERR SYNTAX"];
}

function main() {
  const store = new Store();
  const journal = new Journal();
  const input = fs.readFileSync(0, "utf8");
  for (const line of input.split("\n")) {
    const tokens = splitLine(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    for (const out of dispatch(store, journal, tokens)) {
      console.log(out);
    }
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { dispatch, main };
