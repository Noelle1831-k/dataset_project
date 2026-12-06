"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const query = require("./query");
const history = require("./history");

function dispatch(st, hist, toks) {
  const cmd = toks[0];
  const rest = toks.slice(1);
  if (cmd === "EMP") {
    return [mutations.addEmp(st, rest, hist)];
  }
  if (cmd === "TASK") {
    return [mutations.addTask(st, rest, hist)];
  }
  if (cmd === "ASSIGN") {
    return [mutations.assignTask(st, rest, hist)];
  }
  if (cmd === "MOVE") {
    return [mutations.moveTask(st, rest, hist)];
  }
  if (cmd === "PROG") {
    return [mutations.progressTask(st, rest, hist)];
  }
  if (cmd === "REPORT") {
    return query.report(st, rest);
  }
  if (cmd === "UNDO") {
    return [history.undo(st, hist)];
  }
  return ["ERR UNKNOWN"];
}

function run(text) {
  const st = store.createStore();
  const hist = history.newHistory();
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
    const results = dispatch(st, hist, toks);
    for (const line of results) {
      out.push(line);
    }
  }
  return out;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = run(input);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run, main };
