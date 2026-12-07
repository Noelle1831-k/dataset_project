"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function runMutation(storeObj, hist, verb, args) {
  hist.record(storeObj);
  const result = mutations.applyMutation(storeObj, verb, args);
  if (result.err !== null) {
    hist.discard();
    return ["ERR " + result.err];
  }
  return result.lines;
}

function dispatch(storeObj, hist, verb, args) {
  if (verb === "ADD" || verb === "LOG" || verb === "DONE" || verb === "DEL") {
    return runMutation(storeObj, hist, verb, args);
  }
  if (verb === "UNDO") {
    if (args.length !== 0) {
      return ["ERR ARG"];
    }
    const remaining = hist.undo(storeObj);
    if (remaining === null) {
      return ["ERR EMPTY"];
    }
    return ["OK UNDO " + remaining];
  }
  let result = null;
  if (verb === "LIST") {
    result = query.runList(storeObj, args);
  } else if (verb === "RANK") {
    result = ranking.runRank(storeObj, args);
  } else if (verb === "STATS") {
    result = analytics.runStats(storeObj, args);
  } else if (verb === "PLAN") {
    result = analytics.runPlan(storeObj, args);
  } else {
    return ["ERR CMD"];
  }
  if (result.err !== null) {
    return ["ERR " + result.err];
  }
  return result.lines;
}

function execute(storeObj, hist, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  return dispatch(storeObj, hist, tokens[0].toUpperCase(), tokens.slice(1));
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const storeObj = new store.Store();
  const hist = new history.History();
  const output = [];
  const lines = text.split("\n");
  for (const raw of lines) {
    const trimmed = raw.trim();
    if (trimmed.length === 0) {
      continue;
    }
    const tokens = parser.tokenize(trimmed);
    if (tokens.length > 0 && tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    let result = [];
    try {
      result = execute(storeObj, hist, trimmed);
    } catch (error) {
      result = ["ERR CMD"];
    }
    for (const out of result) {
      output.push(out);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

if (require.main === module) {
  main();
}

module.exports = { runMutation, dispatch, execute, main };
