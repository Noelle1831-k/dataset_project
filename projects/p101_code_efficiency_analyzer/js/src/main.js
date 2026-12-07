"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(tokens, table, journal) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "ADD") {
    mutations.cmdAdd(table, journal, args);
  } else if (command === "UPDATE") {
    mutations.cmdUpdate(table, journal, args);
  } else if (command === "DEL") {
    mutations.cmdDel(table, journal, args);
  } else if (command === "UNDO") {
    mutations.cmdUndo(table, journal, args);
  } else if (command === "QUERY") {
    query.cmdQuery(table, args);
  } else if (command === "RANK") {
    ranking.cmdRank(table, args);
  } else if (command === "STATS") {
    analytics.cmdStats(table, args);
  } else {
    console.log("ERR UNKNOWN");
  }
}

function main() {
  const table = new store.Store();
  const journal = new history.History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (const line of lines) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    dispatch(tokens, table, journal);
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { dispatch, main };
