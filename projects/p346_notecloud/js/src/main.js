"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");
const historyModule = require("./history");

function dispatch(state, history, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "NB") {
    return mutations.cmdNb(state, args);
  }
  if (command === "NOTE") {
    return mutations.cmdNote(state, history, args);
  }
  if (command === "EDIT") {
    return mutations.cmdEdit(state, history, args);
  }
  if (command === "DEL") {
    return mutations.cmdDel(state, history, args);
  }
  if (command === "UNDO") {
    return mutations.cmdUndo(state, history, args);
  }
  if (command === "SYNC") {
    return mutations.cmdSync(state, args);
  }
  if (command === "LIST") {
    return query.cmdList(state, args);
  }
  if (command === "TOP") {
    return ranking.cmdTop(state, args);
  }
  if (command === "STATS") {
    return analytics.cmdStats(state, args);
  }
  if (command === "QUIT") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return null;
  }
  return ["ERR SYNTAX"];
}

function run(input) {
  const state = new storeModule.Store();
  const history = new historyModule.History();
  const out = [];
  for (const raw of input.split("\n")) {
    const trimmed = raw.trim();
    if (trimmed.length === 0) {
      continue;
    }
    const tokens = trimmed.split(/\s+/);
    const result = dispatch(state, history, tokens);
    if (result === null) {
      break;
    }
    for (const line of result) {
      out.push(line);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input);
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, run };
