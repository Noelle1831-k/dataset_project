"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const { History } = require("./history");
const { tokenize } = require("./parser");
const { Store } = require("./store");

function handle(store, history, tokens) {
  const cmd = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (cmd === "ADD") {
    return mutations.applyAdd(store, history, args);
  }
  if (cmd === "UPDATE") {
    return mutations.applyUpdate(store, history, args);
  }
  if (cmd === "MITIGATE") {
    return mutations.applyMitigate(store, history, args);
  }
  if (cmd === "DEL") {
    return mutations.applyDelete(store, history, args);
  }
  if (cmd === "UNDO") {
    if (args.length > 0) {
      return ["ERR SYNTAX"];
    }
    const outcome = history.undo(store);
    if (outcome === null) {
      return ["ERR UNDO_EMPTY"];
    }
    return ["OK UNDO " + outcome.action + " " + outcome.aid];
  }
  if (cmd === "SHOW") {
    return query.applyShow(store, args);
  }
  if (cmd === "QUERY") {
    return query.applyQuery(store, args);
  }
  if (cmd === "TOP") {
    return ranking.applyTop(store, args);
  }
  if (cmd === "STATS") {
    if (args.length > 0) {
      return ["ERR SYNTAX"];
    }
    return [analytics.statsLine(store)];
  }
  if (cmd === "LOG") {
    if (args.length > 0) {
      return ["ERR SYNTAX"];
    }
    return history.logLines();
  }
  return ["ERR SYNTAX"];
}

function run(text) {
  const store = new Store();
  const history = new History();
  const output = [];
  for (const line of text.split("\n")) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].startsWith("#")) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const result = handle(store, history, tokens);
    for (const row of result) {
      output.push(row);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { handle, run };
