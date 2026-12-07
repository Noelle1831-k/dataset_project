"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const parser = require("./parser");
const ranking = require("./ranking");
const { History } = require("./history");
const mutations = require("./mutations");
const { Store } = require("./store");

function planLines(items) {
  const result = ranking.plan(items);
  const lines = ["SCHED " + result.assignments.length + " " + result.late.length + " " + result.usedDays];
  for (let i = 0; i < result.assignments.length; i += 1) {
    const slot = result.assignments[i];
    lines.push("A " + slot.tid + " " + slot.day + " " + slot.start + " " + slot.end);
  }
  for (let i = 0; i < result.late.length; i += 1) {
    const task = result.late[i];
    lines.push("L " + task.tid + " " + task.deadline);
  }
  return lines;
}

function rankLines(items, limit) {
  const pairs = ranking.ranked(items, limit);
  const lines = ["RANK " + pairs.length];
  for (let i = 0; i < pairs.length; i += 1) {
    lines.push((i + 1) + " " + pairs[i].tid + " " + pairs[i].score);
  }
  return lines;
}

function dispatch(store, history, tokens) {
  const verb = tokens[0];
  const args = tokens.slice(1);
  if (verb === "ADD") {
    return mutations.cmdAdd(store, history, args);
  }
  if (verb === "UPD") {
    return mutations.cmdUpdate(store, history, args);
  }
  if (verb === "DEL") {
    return mutations.cmdDelete(store, history, args);
  }
  if (verb === "UNDO") {
    return mutations.cmdUndo(store, history, args);
  }
  if (verb === "SCHED") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return planLines(store.items);
  }
  if (verb === "RANK") {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const limit = parser.parseIntStrict(args[0]);
    if (limit === null) {
      return ["ERR ARG"];
    }
    if (!parser.inRange(limit, 1, 1000)) {
      return ["ERR RANGE"];
    }
    return rankLines(store.items, limit);
  }
  if (verb === "STATS") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return analytics.statsLines(store.items);
  }
  return ["ERR SYNTAX"];
}

function run() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split("\n");
  const out = [];
  for (let i = 0; i < rows.length; i += 1) {
    const tokens = parser.splitTokens(rows[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const produced = dispatch(store, history, tokens);
    for (let j = 0; j < produced.length; j += 1) {
      out.push(produced[j]);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

run();
