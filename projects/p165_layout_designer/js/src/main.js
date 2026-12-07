"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const QUIT_WORDS = ["QUIT", "EXIT"];

function dispatch(state, tokens) {
  const name = parser.commandName(tokens);
  if (name === "DEFINE") {
    return mutations.applyDefine(state, tokens);
  }
  if (name === "MOVE") {
    return mutations.applyMove(state, tokens);
  }
  if (name === "RESIZE") {
    return mutations.applyResize(state, tokens);
  }
  if (name === "ALIGN") {
    return mutations.applyAlign(state, tokens);
  }
  if (name === "SELECT") {
    return query.applySelect(state, tokens);
  }
  if (name === "TOP") {
    return ranking.applyTop(state, tokens);
  }
  if (name === "GRID") {
    return mutations.applyGrid(state, tokens);
  }
  if (name === "STATS") {
    return analytics.applyStats(state, tokens);
  }
  if (name === "EXPORT") {
    return query.applyExport(state, tokens);
  }
  if (name === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    const reverted = history.undo(state);
    if (reverted === null) {
      return ["ERR EMPTY"];
    }
    return ["OK UNDO " + reverted];
  }
  return ["ERR UNKNOWN"];
}

function runStream(text, out) {
  const state = store.newState();
  for (const raw of text.split(/\r?\n/)) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (QUIT_WORDS.indexOf(parser.commandName(tokens)) >= 0) {
      break;
    }
    const lines = dispatch(state, tokens);
    for (const line of lines) {
      out.write(line + "\n");
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  process.exitCode = runStream(text, process.stdout);
  return process.exitCode;
}

main();
