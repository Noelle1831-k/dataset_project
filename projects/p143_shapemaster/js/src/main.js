"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(state, tokens) {
  const cmd = tokens[0];
  const rest = tokens.slice(1);
  if (cmd === "ADD") {
    return mutations.opAdd(state, rest);
  }
  if (cmd === "DEL") {
    return mutations.opDel(state, rest);
  }
  if (cmd === "MOVE") {
    return mutations.opMove(state, rest);
  }
  if (cmd === "STYLE") {
    return mutations.opStyle(state, rest);
  }
  if (cmd === "GROUP") {
    return mutations.opGroup(state, rest);
  }
  if (cmd === "ALIGN") {
    return mutations.opAlign(state, rest);
  }
  if (cmd === "LIST") {
    return query.cmdList(state, rest);
  }
  if (cmd === "RANK") {
    return ranking.cmdRank(state, rest);
  }
  if (cmd === "STATS") {
    return analytics.cmdStats(state, rest);
  }
  if (cmd === "UNDO") {
    if (rest.length !== 0) {
      return "ERR SYNTAX";
    }
    const remaining = history.undo(state);
    if (remaining < 0) {
      return "ERR NO_UNDO";
    }
    return "OK UNDO " + remaining;
  }
  return "ERR CMD";
}

function run(text) {
  const state = store.initState();
  const outputs = [];
  const lines = text.split("\n");
  for (const raw of lines) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const result = dispatch(state, tokens);
    if (result !== "") {
      outputs.push(result);
    }
  }
  return outputs;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const outputs = run(text);
  for (const block of outputs) {
    console.log(block);
  }
}

main();

module.exports = { dispatch, run };
