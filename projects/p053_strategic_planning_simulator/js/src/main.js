"use strict";

const fs = require("fs");
const { Store } = require("./store");
const { History } = require("./history");
const { commandAndArgs, parseInteger } = require("./parser");
const { opAdd, opUpdate, opDelete, opStep } = require("./mutations");
const { opList, opQuery } = require("./query");
const { opTop } = require("./ranking");
const { opEval, opStats } = require("./analytics");

class Engine {
  constructor() {
    this.store = new Store();
    this.history = new History();
  }

  mutationFor(cmd) {
    if (cmd === "ADD") {
      return opAdd;
    }
    if (cmd === "UPDATE") {
      return opUpdate;
    }
    if (cmd === "DELETE") {
      return opDelete;
    }
    if (cmd === "STEP") {
      return opStep;
    }
    return null;
  }

  runMutation(handler, args) {
    const snap = this.store.snapshot();
    const result = handler(this.store, args);
    if (result.indexOf("ERR") === 0) {
      return [result];
    }
    this.history.push(snap);
    return [result];
  }

  dispatch(cmd, args) {
    if (cmd === "INIT") {
      return this.doInit(args);
    }
    if (cmd === "UNDO") {
      return this.doUndo(args);
    }
    const handler = this.mutationFor(cmd);
    if (handler !== null) {
      return this.runMutation(handler, args);
    }
    if (cmd === "LIST") {
      return opList(this.store, args);
    }
    if (cmd === "QUERY") {
      return opQuery(this.store, args);
    }
    if (cmd === "TOP") {
      return opTop(this.store, args);
    }
    if (cmd === "EVAL") {
      return opEval(this.store, args);
    }
    if (cmd === "STATS") {
      return opStats(this.store, args);
    }
    return ["ERR CMD"];
  }

  doInit(args) {
    if (args.length !== 1) {
      return ["ERR ARG"];
    }
    const budget = parseInteger(args[0]);
    if (budget === null) {
      return ["ERR ARG"];
    }
    if (budget < 0 || budget > 1000000000) {
      return ["ERR RANGE"];
    }
    this.store.reset(budget);
    this.history.clear();
    return ["OK INIT"];
  }

  doUndo(args) {
    if (args.length > 0) {
      return ["ERR ARG"];
    }
    if (!this.history.undo(this.store)) {
      return ["ERR EMPTY"];
    }
    return ["OK UNDO"];
  }
}

function runAll(text) {
  const engine = new Engine();
  const lines = text.split("\n");
  const out = [];
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].trim();
    if (!line) {
      continue;
    }
    const [cmd, args] = commandAndArgs(line);
    if (cmd === "QUIT") {
      break;
    }
    if (cmd === null) {
      continue;
    }
    for (const item of engine.dispatch(cmd, args)) {
      out.push(item);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = runAll(text);
  process.stdout.write(out.length > 0 ? out.join("\n") + "\n" : "");
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { Engine, runAll, main };
