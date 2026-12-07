"use strict";

const fs = require("fs");

const { History } = require("./history");
const {
  cmdAttack, cmdBuild, cmdInit, cmdRecruit, cmdResearch, cmdTick,
} = require("./mutations");
const { err, keyword, tokenize } = require("./parser");
const { dispatchQuery } = require("./query");
const { Store } = require("./store");

function cmdUndo(store, hist, tokens) {
  if (tokens.length !== 1) {
    return [err("BAD_SYNTAX")];
  }
  const label = hist.undo(store);
  if (label === null) {
    return [err("EMPTY_HISTORY")];
  }
  return ["OK UNDO " + label + " kingdoms=" + store.count()];
}

function handle(store, hist, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const verb = tokens[0].toUpperCase();
  if (verb === "INIT") {
    return cmdInit(store, hist, tokens);
  }
  if (verb === "BUILD") {
    return cmdBuild(store, hist, tokens);
  }
  if (verb === "RESEARCH") {
    return cmdResearch(store, hist, tokens);
  }
  if (verb === "RECRUIT") {
    return cmdRecruit(store, hist, tokens);
  }
  if (verb === "ATTACK") {
    return cmdAttack(store, hist, tokens);
  }
  if (verb === "TICK") {
    return cmdTick(store, hist, tokens);
  }
  if (verb === "UNDO") {
    return cmdUndo(store, hist, tokens);
  }
  if (verb === "QUERY") {
    return dispatchQuery(store, tokens);
  }
  return [err("UNKNOWN_CMD")];
}

function run(text) {
  const store = new Store();
  const hist = new History();
  const output = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const raw = lines[i];
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (keyword(tokens[0]) === "quit") {
      break;
    }
    const produced = handle(store, hist, raw);
    for (let k = 0; k < produced.length; k += 1) {
      output.push(produced[k]);
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = run(text);
  for (let i = 0; i < output.length; i += 1) {
    process.stdout.write(output[i] + "\n");
  }
  return 0;
}

process.exitCode = main();

module.exports = { handle, run, cmdUndo };
