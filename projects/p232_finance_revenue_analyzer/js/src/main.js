"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");

const SYNTAX = "ERR SYNTAX";

function dispatch(store, tokens) {
  const command = parser.commandOf(tokens);
  if (command === "SOURCE") {
    if (tokens.length !== 4) {
      return [SYNTAX];
    }
    const error = mutations.applySource(store, tokens[1], tokens[2], tokens[3]);
    return error === null ? [`OK SOURCE ${tokens[1]}`] : [error];
  }
  if (command === "TARGET") {
    if (tokens.length !== 3) {
      return [SYNTAX];
    }
    const error = mutations.applyTarget(store, tokens[1], tokens[2]);
    return error === null ? [`OK TARGET ${tokens[1]}`] : [error];
  }
  if (command === "BOOK") {
    if (tokens.length !== 3) {
      return [SYNTAX];
    }
    const error = mutations.applyBook(store, tokens[1], tokens[2]);
    return error === null ? [`OK BOOK ${tokens[1]}`] : [error];
  }
  if (command === "UNBOOK") {
    if (tokens.length !== 3) {
      return [SYNTAX];
    }
    const error = mutations.applyUnbook(store, tokens[1], tokens[2]);
    return error === null ? [`OK UNBOOK ${tokens[1]}`] : [error];
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return [SYNTAX];
    }
    const result = history.undo(store);
    if (result.error !== null) {
      return [result.error];
    }
    return [`OK UNDO ${result.op} ${result.id}`];
  }
  if (command === "GET") {
    if (tokens.length !== 2) {
      return [SYNTAX];
    }
    return query.showLines(store, tokens[1]);
  }
  if (command === "LIST") {
    if (tokens.length > 2) {
      return [SYNTAX];
    }
    if (tokens.length === 2) {
      return query.filterByCategory(store, tokens[1]);
    }
    return query.listLines(store);
  }
  if (command === "TOP") {
    if (tokens.length !== 2) {
      return [SYNTAX];
    }
    return ranking.topLines(store, tokens[1]);
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return [SYNTAX];
    }
    return analytics.statsLines(store);
  }
  return [SYNTAX];
}

function run(text) {
  const store = storeModule.newStore();
  const out = [];
  const rows = text.split("\n");
  for (const raw of rows) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (parser.commandOf(tokens) === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      out.push(SYNTAX);
      continue;
    }
    for (const line of dispatch(store, tokens)) {
      out.push(line);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  if (lines.length > 0) {
    process.stdout.write(`${lines.join("\n")}\n`);
  }
  return 0;
}

process.exit(main());
