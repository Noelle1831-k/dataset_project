"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const { Store } = require("./store");
const { History, doUndo } = require("./history");
const { doInit, doAdd, doDel, doRun, ERR_CMD } = require("./mutations");
const { doQuery } = require("./query");
const { doRank } = require("./ranking");
const { doStats } = require("./analytics");

const MUTATORS = ["INIT", "ADD", "DEL", "RUN"];

function dispatch(store, history, tokens) {
  const cmd = tokens[0];
  if (cmd === "INIT") {
    return doInit(store, tokens);
  }
  if (cmd === "ADD") {
    return doAdd(store, tokens);
  }
  if (cmd === "DEL") {
    return doDel(store, tokens);
  }
  if (cmd === "RUN") {
    return doRun(store, tokens);
  }
  if (cmd === "UNDO") {
    return doUndo(store, history, tokens);
  }
  if (cmd === "QUERY") {
    return doQuery(store, tokens);
  }
  if (cmd === "RANK") {
    return doRank(store, tokens);
  }
  if (cmd === "STATS") {
    return doStats(store, tokens);
  }
  return [[ERR_CMD], false];
}

function main() {
  const store = new Store();
  const history = new History();
  const data = fs.readFileSync(0, "utf8");
  const rows = data.split("\n");
  for (const raw of rows) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const mutating = MUTATORS.includes(tokens[0]);
    if (mutating) {
      history.push(store);
    }
    const [lines, changed] = dispatch(store, history, tokens);
    if (mutating && !changed) {
      history.drop();
    }
    for (const text of lines) {
      process.stdout.write(text + "\n");
    }
  }
  return 0;
}

process.exitCode = main();
