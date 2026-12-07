"use strict";

const fs = require("fs");
const { tokenizeLine } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { reset, place, remove } = require("./mutations");
const { show } = require("./query");
const { top } = require("./ranking");
const { stats } = require("./analytics");

function dispatch(store, history, tokens) {
  const command = tokens[0];
  if (command === "RESET") {
    return reset(store, history, tokens);
  }
  if (command === "PLACE") {
    return place(store, history, tokens);
  }
  if (command === "REMOVE") {
    return remove(store, history, tokens);
  }
  if (command === "UNDO") {
    if (!store.hasCanvas()) {
      return "ERR NO_CANVAS";
    }
    if (tokens.length !== 1) {
      return "ERR ARG";
    }
    return history.undo(store);
  }
  if (command === "SHOW") {
    return show(store, tokens);
  }
  if (command === "TOP") {
    return top(store, tokens);
  }
  if (command === "STATS") {
    if (!store.hasCanvas()) {
      return "ERR NO_CANVAS";
    }
    if (tokens.length !== 1) {
      return "ERR ARG";
    }
    return stats(store);
  }
  return "ERR UNKNOWN_COMMAND";
}

function run(text, output) {
  const store = new Store();
  const history = new History();
  const lines = text.split(/\r?\n/);
  for (const line of lines) {
    const tokens = tokenizeLine(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens.length === 1 && (tokens[0] === "QUIT" || tokens[0] === "EOF")) {
      break;
    }
    const result = dispatch(store, history, tokens);
    if (result !== "") {
      output.write(result + "\n");
    }
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input, process.stdout);
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, run };
