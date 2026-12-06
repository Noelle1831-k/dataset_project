"use strict";

const fs = require("fs");
const { Store } = require("./store");
const { History, doUndo } = require("./history");
const { doAddExp, doAddTrial, doSetState, doReset } = require("./mutations");
const { doListExp } = require("./query");
const { doTopExp } = require("./ranking");
const { doStats } = require("./analytics");

class Engine {
  constructor() {
    this.store = new Store();
    this.hist = new History();
  }

  dispatch(line) {
    const parts = line.split(/\s+/);
    if (parts.length === 0) {
      return [];
    }
    const cmd = parts[0];
    if (cmd === "ADD_EXP") {
      return doAddExp(this.store, this.hist, parts);
    }
    if (cmd === "ADD_TRIAL") {
      return doAddTrial(this.store, this.hist, parts);
    }
    if (cmd === "SET_STATE") {
      return doSetState(this.store, this.hist, parts);
    }
    if (cmd === "UNDO") {
      return doUndo(this.store, this.hist, parts);
    }
    if (cmd === "LIST_EXP") {
      return doListExp(this.store, parts);
    }
    if (cmd === "TOP_EXP") {
      return doTopExp(this.store, parts);
    }
    if (cmd === "STATS") {
      return doStats(this.store, parts);
    }
    if (cmd === "RESET") {
      return doReset(this.store, this.hist);
    }
    return ["ERR UNKNOWN"];
  }
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const engine = new Engine();
  const out = [];
  const lines = data.split("\n");
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    if (line === "QUIT" || line === "EOF") {
      break;
    }
    const rows = engine.dispatch(line);
    for (const row of rows) {
      out.push(row);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();

module.exports = { Engine, main };
