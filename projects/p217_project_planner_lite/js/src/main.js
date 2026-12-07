"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const { Store } = require("./store");
const { History, cmdUndo } = require("./history");
const { cmdInit, cmdAdd, cmdLog, cmdDel, cmdDay } = require("./mutations");
const { reportAll, reportOpen, reportDone, reportOverdue, reportDue,
  reportTask } = require("./query");
const { reportTop } = require("./ranking");
const { reportStats } = require("./analytics");

function reportDispatch(store, tokens) {
  if (tokens.length < 2) {
    return ["ERR SYNTAX"];
  }
  const mode = tokens[1].toLowerCase();
  const rest = tokens.slice(2);
  if (mode === "all" && rest.length === 0) {
    return reportAll(store);
  }
  if (mode === "open" && rest.length === 0) {
    return reportOpen(store);
  }
  if (mode === "done" && rest.length === 0) {
    return reportDone(store);
  }
  if (mode === "overdue" && rest.length === 0) {
    return reportOverdue(store);
  }
  if (mode === "stats" && rest.length === 0) {
    return reportStats(store);
  }
  if (mode === "due") {
    return reportDue(store, rest);
  }
  if (mode === "task") {
    return reportTask(store, rest);
  }
  if (mode === "top") {
    return reportTop(store, rest);
  }
  return ["ERR SYNTAX"];
}

function handle(store, history, tokens, ready) {
  const command = tokens[0].toUpperCase();
  if (command === "INIT") {
    return { result: cmdInit(store, history, tokens), ready: true };
  }
  if (!ready) {
    return { result: "ERR NO_INIT", ready: false };
  }
  if (command === "ADD") {
    return { result: cmdAdd(store, history, tokens), ready: true };
  }
  if (command === "LOG") {
    return { result: cmdLog(store, history, tokens), ready: true };
  }
  if (command === "DEL") {
    return { result: cmdDel(store, history, tokens), ready: true };
  }
  if (command === "DAY") {
    return { result: cmdDay(store, history, tokens), ready: true };
  }
  if (command === "UNDO") {
    return { result: cmdUndo(store, history, tokens), ready: true };
  }
  if (command === "REPORT") {
    return { result: reportDispatch(store, tokens), ready: true };
  }
  return { result: "ERR UNKNOWN", ready: true };
}

function run(input) {
  const store = new Store();
  const history = new History();
    let ready = false;
  const output = [];
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      if (tokens.length !== 1) {
        output.push("ERR SYNTAX");
        continue;
      }
      break;
    }
    const next = handle(store, history, tokens, ready);
    ready = next.ready;
    if (Array.isArray(next.result)) {
      for (const line of next.result) {
        output.push(line);
      }
    } else {
      output.push(next.result);
    }
  }
  return output;
}

const data = fs.readFileSync(0, "utf8");
const result = run(data);
if (result.length > 0) {
  process.stdout.write(result.join("\n") + "\n");
}

module.exports = { reportDispatch, handle, run };
