"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function execute(state, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const command = tokens[0].toUpperCase();
  if (command === "ADD") {
    return [mutations.add(state, tokens)];
  }
  if (command === "UPDATE") {
    return [mutations.update(state, tokens)];
  }
  if (command === "DELETE") {
    return [mutations.remove(state, tokens)];
  }
  if (command === "UNDO") {
    return tokens.length === 1 ? [history.undo(state)] : ["ERR SYNTAX"];
  }
  if (command === "SHOW") {
    return query.show(state, tokens);
  }
  if (command === "TOP") {
    return ranking.top(state, tokens);
  }
  if (command === "STATS") {
    return analytics.stats(state, tokens);
  }
  return ["ERR SYNTAX"];
}

function main() {
  const state = store.newState();
  const source = fs.readFileSync(0, "utf8");
  const lines = source.split(/\r?\n/);
  for (const raw of lines) {
    const tokens = parser.tokenize(raw);
    if (tokens.length > 0 && tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    for (const output of execute(state, raw)) {
      console.log(output);
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { execute, main };
