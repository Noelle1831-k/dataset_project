"use strict";

// SafeScan stdin/stdout command router and execution loop.

const fs = require("fs");
const { splitTokens } = require("./parser");
const { Store } = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const HANDLERS = {
  ADD: mutations.cmdAdd,
  SCAN: mutations.cmdScan,
  INTEGRITY: mutations.cmdIntegrity,
  SET: mutations.cmdSet,
  DEL: mutations.cmdDel,
  UNDO: history.undo,
  SHOW: query.cmdShow,
  LIST: query.cmdList,
  RANK: ranking.cmdRank,
  STATS: analytics.cmdStats,
};

function handle(command, tokens, store) {
  if (command === "HIST") {
    if (tokens.length !== 0) {
      return "ERR SYNTAX";
    }
    return "HIST " + history.depth(store);
  }
  if (!Object.prototype.hasOwnProperty.call(HANDLERS, command)) {
    return "ERR SYNTAX";
  }
  return HANDLERS[command](tokens, store);
}

function runLoop(text, sink) {
  const store = new Store();
  const lines = text.split("\n");
  for (const line of lines) {
    const tokens = splitTokens(line);
    if (tokens.length === 0) {
      continue;
    }
    const command = tokens[0].toUpperCase();
    if (command === "QUIT") {
      return 0;
    }
    sink.write(handle(command, tokens.slice(1), store) + "\n");
  }
  return 0;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  return runLoop(data, process.stdout);
}

if (require.main === module) {
  main();
}

module.exports = { handle, runLoop, main, HANDLERS };
