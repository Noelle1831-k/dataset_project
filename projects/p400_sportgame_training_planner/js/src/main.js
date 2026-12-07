"use strict";

const fs = require("fs");
const { ERR_ARG, ERR_NOINIT, ERR_SYNTAX, arity, parseBounded, parseId, parseName, tokenize } = require("./parser");
const { MAX_ITEM_NAME, MIN_CAPACITY, MAX_CAPACITY, Store } = require("./store");
const { History } = require("./history");
const { applyMutation } = require("./mutations");
const { renderList } = require("./query");
const { renderTop } = require("./ranking");
const { renderStats, renderState } = require("./analytics");

const STATEFUL = ["ADD", "UPDATE", "DEL", "UNDO", "LIST", "TOP", "STATS", "STATE"];

function dispatch(store, history, tokens) {
  const cmd = tokens[0].toUpperCase();
  if (STATEFUL.indexOf(cmd) < 0 && cmd !== "INIT") {
    return ERR_SYNTAX;
  }
  if (cmd === "INIT") {
    if (!arity(tokens, 4)) {
      return ERR_SYNTAX;
    }
    const athlete = parseName(tokens[1], MAX_ITEM_NAME);
    const sport = parseName(tokens[2], MAX_ITEM_NAME);
    const capacity = parseBounded(tokens[3], MIN_CAPACITY, MAX_CAPACITY);
    if (athlete === null || sport === null || capacity === null) {
      return ERR_ARG;
    }
    store.reset(athlete, sport, capacity);
    history.clear();
    return "OK INIT";
  }
  if (cmd === "STATS" || cmd === "STATE" || cmd === "UNDO") {
    if (!arity(tokens, 1)) {
      return ERR_SYNTAX;
    }
    if (!store.ready) {
      return ERR_NOINIT;
    }
    if (cmd === "STATE") {
      return renderState(store);
    }
    if (cmd === "STATS") {
      return renderStats(store);
    }
    return history.undo(store);
  }
  if (cmd === "LIST") {
    if (tokens.length < 1 || tokens.length > 2) {
      return ERR_SYNTAX;
    }
    if (!store.ready) {
      return ERR_NOINIT;
    }
    let minCost = 0;
    if (tokens.length === 2) {
      minCost = parseBounded(tokens[1], 0, MAX_CAPACITY);
      if (minCost === null) {
        return ERR_ARG;
      }
    }
    return renderList(store, minCost);
  }
  if (cmd === "TOP") {
    if (!arity(tokens, 2)) {
      return ERR_SYNTAX;
    }
    if (!store.ready) {
      return ERR_NOINIT;
    }
    const limit = parseBounded(tokens[1], 1, 1000);
    if (limit === null) {
      return ERR_ARG;
    }
    return renderTop(store, limit);
  }
  if (cmd === "DEL") {
    if (!arity(tokens, 2)) {
      return ERR_SYNTAX;
    }
    if (!store.ready) {
      return ERR_NOINIT;
    }
    const itemId = parseId(tokens[1]);
    if (itemId === null) {
      return ERR_ARG;
    }
    return applyMutation(store, history, "DEL", [itemId]);
  }
  if (!arity(tokens, 5)) {
    return ERR_SYNTAX;
  }
  if (!store.ready) {
    return ERR_NOINIT;
  }
  let name = null;
  let itemId = null;
  if (cmd === "ADD") {
    name = parseName(tokens[1], MAX_ITEM_NAME);
  } else {
    itemId = parseId(tokens[1]);
    if (itemId === null) {
      return ERR_ARG;
    }
  }
  const sets = parseBounded(tokens[2], 1, 20);
  const reps = parseBounded(tokens[3], 1, 100);
  const load = parseBounded(tokens[4], 0, 500);
  if (sets === null || reps === null || load === null) {
    return ERR_ARG;
  }
  if (cmd === "ADD") {
    if (name === null) {
      return ERR_ARG;
    }
    return applyMutation(store, history, "ADD", [name, sets, reps, load]);
  }
  return applyMutation(store, history, "UPDATE", [itemId, sets, reps, load]);
}

function run(store, history, text, out) {
  const raw = text.split("\n");
  for (let index = 0; index < raw.length; index += 1) {
    const tokens = tokenize(raw[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const result = dispatch(store, history, tokens);
    if (Array.isArray(result)) {
      for (let pos = 0; pos < result.length; pos += 1) {
        out.push(result[pos]);
      }
    } else {
      out.push(result);
    }
  }
}

function main() {
  const store = new Store();
  const history = new History();
  const text = fs.readFileSync(0, "utf8");
  const out = [];
  run(store, history, text, out);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

main();
