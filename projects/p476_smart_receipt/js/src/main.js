"use strict";
// Command router and stdin -> stdout execution loop.
const fs = require("fs");
const { Store } = require("./store");
const { History } = require("./history");
const { tokenize } = require("./parser");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(store, history, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "ADD") {
    return [mutations.applyAdd(store, history, args)];
  }
  if (command === "UPD") {
    return [mutations.applyUpd(store, history, args)];
  }
  if (command === "DEL") {
    return [mutations.applyDel(store, history, args)];
  }
  if (command === "GET") {
    return query.handleGet(store, args);
  }
  if (command === "LIST") {
    return query.handleList(store, args);
  }
  if (command === "TOP") {
    return ranking.handleTop(store, args);
  }
  if (command === "STAT") {
    return analytics.handleStat(store, args);
  }
  if (command === "UNDO") {
    return [history.undo(store)];
  }
  return ["ERR CMD"];
}

function runStream(text, write) {
  const store = new Store();
  const history = new History();
  const rows = text.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const tokens = tokenize(rows[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const lines = dispatch(store, history, tokens);
    for (let j = 0; j < lines.length; j += 1) {
      write(lines[j] + "\n");
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  runStream(input, (line) => process.stdout.write(line));
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, runStream, main };
