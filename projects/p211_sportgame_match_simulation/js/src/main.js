"use strict";

const fs = require("fs");
const prs = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function handle(state, stack, line) {
  const tokens = prs.splitLine(line);
  if (tokens.length === 0) {
    return [];
  }
  const command = prs.upper(tokens[0]);
  const args = tokens.slice(1);
  if (command === "QUIT") {
    return null;
  }
  if (command === "INIT") {
    const error = mutations.initMatch(state, args);
    if (error !== null) {
      return ["ERR " + error];
    }
    history.reset(stack);
    return [];
  }
  if (command === "SIGN") {
    const error = mutations.signPlayer(state, args);
    return error === null ? [] : ["ERR " + error];
  }
  if (command === "ACT") {
    const error = mutations.actTick(state, args, stack);
    return error === null ? [] : ["ERR " + error];
  }
  if (command === "UNDO") {
    const error = history.undo(state, stack);
    return error === null ? [] : ["ERR " + error];
  }
  if (command === "STATE") {
    if (args.length !== 0) {
      return ["ERR ARGS"];
    }
    if (!state.ready) {
      return ["ERR NOINIT"];
    }
    return [query.stateLine(state)];
  }
  if (command === "QUERY") {
    return query.query(state, args);
  }
  if (command === "RANK") {
    return ranking.rankCommand(state, args);
  }
  if (command === "STATS") {
    return analytics.statsCommand(state, args);
  }
  return ["ERR UNKNOWN"];
}

function run(text) {
  const state = store.newState();
  const stack = [];
  const output = [];
  const lines = text.split(/\r\n|\n|\r/);
  for (let index = 0; index < lines.length; index += 1) {
    const result = handle(state, stack, lines[index]);
    if (result === null) {
      break;
    }
    for (let inner = 0; inner < result.length; inner += 1) {
      output.push(result[inner]);
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  for (let index = 0; index < lines.length; index += 1) {
    console.log(lines[index]);
  }
}

main();

module.exports = { handle, run };
