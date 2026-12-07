"use strict";

const fs = require("fs");

const { err, globalLine } = require("./analytics");
const { History } = require("./history");
const { doBlend, doFill, doLayer, doNoise, doSet, doTile } = require("./mutations");
const { parseUint, tokenize } = require("./parser");
const { histLine, statsLine } = require("./query");
const { rankLine } = require("./ranking");
const { Store } = require("./store");

function doUndo(store, history, args) {
  if (args.length !== 1) {
    return err("BADARGS");
  }
  const count = parseUint(args[0]);
  if (count === null || count < 1 || count > 100) {
    return err("RANGE");
  }
  if (!history.canUndo(count)) {
    return err("STACK");
  }
  const done = history.undo(store, count);
  return "OK UNDO " + String(done) + " " + String(history.depth());
}

function dispatch(store, history, tokens) {
  const name = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (name === "LAYER") {
    return doLayer(store, history, args);
  }
  if (name === "SET") {
    return doSet(store, history, args);
  }
  if (name === "FILL") {
    return doFill(store, history, args);
  }
  if (name === "NOISE") {
    return doNoise(store, history, args);
  }
  if (name === "BLEND") {
    return doBlend(store, history, args);
  }
  if (name === "TILE") {
    return doTile(store, history, args);
  }
  if (name === "UNDO") {
    return doUndo(store, history, args);
  }
  if (name === "STATS") {
    if (args.length === 0) {
      return globalLine(store);
    }
    if (args.length !== 1) {
      return err("BADARGS");
    }
    const layer = store.get(args[0]);
    return layer === undefined ? err("NOENT") : statsLine(layer);
  }
  if (name === "HIST") {
    if (args.length !== 1) {
      return err("BADARGS");
    }
    const layer = store.get(args[0]);
    return layer === undefined ? err("NOENT") : histLine(layer);
  }
  if (name === "RANK") {
    if (args.length !== 1) {
      return err("BADARGS");
    }
    const limit = parseUint(args[0]);
    if (limit === null || limit < 1 || limit > 1000) {
      return err("RANGE");
    }
    return rankLine(store, limit);
  }
  return err("SYNTAX");
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const store = new Store();
  const history = new History();
  for (const raw of input.split("\n")) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    process.stdout.write(dispatch(store, history, tokens) + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exit(run());
}
