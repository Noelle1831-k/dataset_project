"use strict";

const fs = require("fs");

const { tokenize } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { add, observe, quarantine, purge } = require("./mutations");
const { list } = require("./query");
const { top } = require("./ranking");
const { health } = require("./analytics");

function dispatch(store, history, tokens) {
  const cmd = tokens.cmd;
  const args = tokens.args;
  if (cmd === "ADD") {
    return add(store, history, args);
  }
  if (cmd === "OBSERVE") {
    return observe(store, history, args);
  }
  if (cmd === "QUARANTINE") {
    return quarantine(store, history, args);
  }
  if (cmd === "PURGE") {
    return purge(store, history, args);
  }
  if (cmd === "UNDO") {
    if (args.length !== 0) {
      return ["ERR ARGS"];
    }
    const action = history.undo(store);
    if (action === null) {
      return ["ERR NOHIST"];
    }
    return ["OK UNDO " + action];
  }
  if (cmd === "LIST") {
    return list(store, args);
  }
  if (cmd === "TOP") {
    return top(store, args);
  }
  if (cmd === "HEALTH") {
    return health(store, args);
  }
  return ["ERR UNKNOWN"];
}

function run(text) {
  const store = new Store();
  const history = new History();
  const output = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = tokenize(lines[i]);
    if (tokens === null) {
      continue;
    }
    if (tokens.cmd === "QUIT") {
      break;
    }
    const produced = dispatch(store, history, tokens);
    for (let j = 0; j < produced.length; j += 1) {
      output.push(produced[j]);
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = run(text);
  const chunks = [];
  for (let i = 0; i < output.length; i += 1) {
    chunks.push(output[i]);
  }
  if (chunks.length > 0) {
    process.stdout.write(chunks.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
