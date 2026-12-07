"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { History } = require("./history");
const { Store } = require("./store");

function handle(command, args, store, history) {
  if (command === "STATS") {
    return analytics.stats(store, args);
  }
  if (command === "LIST") {
    return query.listThreats(store, args);
  }
  if (command === "RANK") {
    return ranking.rank(store, args);
  }
  const response = mutations.dispatch(store, history, command, args);
  if (response !== null) {
    return [response];
  }
  return ["ERR UNKNOWN_CMD"];
}

function execute(line, store, history) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "QUIT") {
    if (args.length > 0) {
      return ["ERR ARGS"];
    }
    return null;
  }
  return handle(command, args, store, history);
}

function run() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  const outputLines = [];
  for (const rawLine of lines) {
    const line = rawLine.replace(/\r$/, "");
    if (line.trim().length === 0) {
      continue;
    }
    const result = execute(line, store, history);
    if (result === null) {
      break;
    }
    for (const outputLine of result) {
      outputLines.push(outputLine);
    }
  }
  if (outputLines.length > 0) {
    process.stdout.write(outputLines.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { handle, execute, run };
