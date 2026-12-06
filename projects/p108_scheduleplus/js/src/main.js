"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeLib = require("./store");
const historyLib = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function handleList(store, args) {
  if (args.length !== 2) {
    return ["ERR ARG"];
  }
  const start = parser.parse_int(args[0]);
  const end = parser.parse_int(args[1]);
  if (start === null || end === null) {
    return ["ERR PARSE"];
  }
  if (!parser.checkWindow(start, end)) {
    return ["ERR RANGE"];
  }
  const rows = query.listWindow(store, start, end);
  const out = ["LIST " + rows.length];
  for (const task of rows) {
    const stop = task.start + task.duration;
    out.push("TASK " + task.id + " " + task.title + " " + task.priority + " " + task.start + " " + stop);
  }
  return out;
}

function handleRank(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const k = parser.parse_int(args[0]);
  if (k === null) {
    return ["ERR PARSE"];
  }
  if (k < 1 || k > 1000) {
    return ["ERR RANGE"];
  }
  const rows = ranking.rankTopk(store, k);
  const out = ["RANK " + rows.length];
  let pos = 1;
  for (const task of rows) {
    out.push("TOP " + pos + " " + task.id + " " + ranking.scoreOf(task));
    pos += 1;
  }
  return out;
}

function handlePlan(store, args) {
  if (args.length !== 2) {
    return ["ERR ARG"];
  }
  const start = parser.parse_int(args[0]);
  const end = parser.parse_int(args[1]);
  if (start === null || end === null) {
    return ["ERR PARSE"];
  }
  if (!parser.checkWindow(start, end)) {
    return ["ERR RANGE"];
  }
  const result = ranking.planWindow(store, start, end);
  const ids = result.chosen.map((task) => task.id).join(",");
  return ["PLAN " + result.total + " " + result.chosen.length + " " + ids];
}

function dispatch(store, hist, cmd, args) {
  if (cmd === "ADD") {
    return mutations.doAdd(store, hist, args);
  }
  if (cmd === "UPDATE") {
    return mutations.doUpdate(store, hist, args);
  }
  if (cmd === "DEL") {
    return mutations.doDelete(store, hist, args);
  }
  if (cmd === "UNDO") {
    return mutations.doUndo(store, hist);
  }
  if (cmd === "LIST") {
    return handleList(store, args);
  }
  if (cmd === "RANK") {
    return handleRank(store, args);
  }
  if (cmd === "CONFLICT") {
    const pairs = query.conflictPairs(store);
    const out = ["CONFLICT " + pairs.length];
    for (const pair of pairs) {
      out.push("PAIR " + pair[0] + " " + pair[1]);
    }
    return out;
  }
  if (cmd === "STATS") {
    return analytics.statsLine(store);
  }
  if (cmd === "PLAN") {
    return handlePlan(store, args);
  }
  return ["ERR CMD"];
}

function run(text) {
  const store = new storeLib.TaskStore();
  const hist = new historyLib.HistoryStack();
  const out = [];
  const lines = text.split("\n");
  for (const raw of lines) {
    const toks = parser.tokenize(raw);
    if (toks.length === 0) {
      continue;
    }
    if (toks[0] === "QUIT") {
      break;
    }
    let produced = [];
    try {
      produced = dispatch(store, hist, toks[0], toks.slice(1));
    } catch (err) {
      produced = ["ERR STATE"];
    }
    for (const line of produced) {
      out.push(line);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = run(text);
  for (const line of out) {
    console.log(line);
  }
}

main();
