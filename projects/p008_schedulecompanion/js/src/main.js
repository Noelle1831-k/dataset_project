"use strict";

const fs = require("fs");
const { parseLine } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { doAdd, doSet, doDel, doAlloc, doProgress } = require("./mutations");
const { doQuery } = require("./query");
const { doRecommend } = require("./ranking");
const { doStats, doReport } = require("./analytics");

class Engine {
  constructor() {
    this.store = new Store();
    this.history = new History();
    this.lines = [];
  }

  emit(text) {
    this.lines.push(text);
  }

  handle(raw) {
    const parsed = parseLine(raw);
    if (parsed.skip) {
      return;
    }
    const cmd = parsed.cmd;
    const args = parsed.args;
    if (cmd === "ADD") {
      doAdd(this.store, this.history, args, (text) => this.emit(text));
    } else if (cmd === "SET") {
      doSet(this.store, this.history, args, (text) => this.emit(text));
    } else if (cmd === "DEL") {
      doDel(this.store, this.history, args, (text) => this.emit(text));
    } else if (cmd === "ALLOC") {
      doAlloc(this.store, this.history, args, (text) => this.emit(text));
    } else if (cmd === "PROGRESS") {
      doProgress(this.store, this.history, args, (text) => this.emit(text));
    } else if (cmd === "RECOMMEND") {
      doRecommend(this.store, args, (text) => this.emit(text));
    } else if (cmd === "QUERY") {
      doQuery(this.store, args, (text) => this.emit(text));
    } else if (cmd === "STATS") {
      doStats(this.store, args, (text) => this.emit(text));
    } else if (cmd === "REPORT") {
      doReport(this.store, args, (text) => this.emit(text));
    } else if (cmd === "UNDO") {
      this.doUndo(args);
    } else {
      this.emit("ERR UNKNOWN");
    }
  }

  doUndo(args) {
    if (args.length !== 0) {
      this.emit("ERR ARGS");
      return;
    }
    const entry = this.history.pop();
    if (entry === null) {
      this.emit("ERR EMPTY");
      return;
    }
    this.store.restore(entry.snapshot);
    this.emit(`UNDO ${entry.op}`);
  }
}

function runLines(lines) {
  const engine = new Engine();
  let i = 0;
  while (i < lines.length) {
    const parsed = parseLine(lines[i]);
    i += 1;
    if (parsed.skip) {
      continue;
    }
    if (parsed.cmd === "QUIT" || parsed.cmd === "EOF") {
      break;
    }
    engine.handle(lines[i - 1]);
  }
  return engine;
}

function readStdin() {
  try {
    return fs.readFileSync(0, "utf8");
  } catch (err) {
    return "";
  }
}

function main() {
  const data = readStdin();
  const engine = runLines(data.split("\n"));
  for (const line of engine.lines) {
    process.stdout.write(`${line}\n`);
  }
  return 0;
}

process.exitCode = main();

module.exports = { Engine, runLines };
