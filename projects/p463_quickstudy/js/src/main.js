"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(command, payload) {
  if (command === "ADD") {
    return mutations.doAdd(payload);
  }
  if (command === "UPDATE") {
    return mutations.doUpdate(payload);
  }
  if (command === "DELETE") {
    return mutations.doDelete(payload);
  }
  if (command === "SEARCH") {
    return query.search(payload);
  }
  if (command === "TOP") {
    return ranking.top(payload);
  }
  if (command === "PLAN") {
    return ranking.plan(payload);
  }
  if (command === "STATS") {
    if (payload !== "") {
      return ["ERR SYNTAX"];
    }
    return analytics.stats();
  }
  if (command === "UNDO") {
    if (payload !== "") {
      return ["ERR SYNTAX"];
    }
    return history.undo();
  }
  return ["ERR UNKNOWN"];
}

function run(text) {
  store.reset();
  history.clear();
  const output = [];
  const lines = text.split(/\r?\n/);
  for (const rawLine of lines) {
    const split = parser.commandSplit(rawLine);
    if (split.command === "") {
      continue;
    }
    if (split.command === "QUIT") {
      break;
    }
    const result = dispatch(split.command, split.payload);
    for (const line of result) {
      output.push(line);
    }
  }
  if (output.length > 0) {
    console.log(output.join("\n"));
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, run };
