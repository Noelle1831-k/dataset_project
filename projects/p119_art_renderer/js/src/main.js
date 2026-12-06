"use strict";

const fs = require("fs");
const { handleStats } = require("./analytics");
const { handleUndo } = require("./history");
const { handleCreate, handleDel, handleFilter, handlePalette, handleSet } = require("./mutations");
const { tokenize } = require("./parser");
const { handleRank } = require("./ranking");
const { Store } = require("./store");

const COMMANDS = new Map([
  ["CREATE", handleCreate],
  ["SET", handleSet],
  ["FILTER", handleFilter],
  ["PALETTE", handlePalette],
  ["STATS", handleStats],
  ["RANK", handleRank],
  ["UNDO", handleUndo],
  ["DEL", handleDel],
]);

function dispatch(store, tokens) {
  if (tokens.length === 0) {
    return [];
  }
  const name = tokens[0].toUpperCase();
  const handler = COMMANDS.get(name);
  if (handler === undefined) {
    return ["ERR UNKNOWN_CMD"];
  }
  return handler(store, tokens.slice(1));
}

function normalize(result) {
  if (Array.isArray(result)) {
    return result;
  }
  if (result === null || result === undefined) {
    return [];
  }
  return [result];
}

function run(text) {
  const store = new Store();
  const lines = [];
  for (const raw of text.split("\n")) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    for (const line of normalize(dispatch(store, tokens))) {
      lines.push(line);
    }
  }
  return lines;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { COMMANDS, dispatch, normalize, run, main };
