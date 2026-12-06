"use strict";

const fs = require("fs");
const parser = require("./parser");
const analytics = require("./analytics");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");

const COMMANDS = {
  CREATE: mutations.handleCreate,
  FLIP: mutations.handleFlip,
  UNDO: mutations.handleUndo,
  STATS: analytics.handleStats,
  LIST: query.handleList,
  RANK: ranking.handleRank,
  REMOVE: mutations.handleRemove,
};

function run(text) {
  const games = Object.create(null);
  const rows = text.split("\n");
  for (const raw of rows) {
    const tokens = parser.tokenize(raw.trim());
    if (tokens.length === 0) {
      continue;
    }
    const { command, args } = parser.splitCommand(tokens);
    if (command === "QUIT") {
      break;
    }
    const handler = COMMANDS[command];
    if (handler === undefined) {
      console.log("ERR UNKNOWN");
      continue;
    }
    const lines = handler(games, args);
    for (const line of lines) {
      console.log(line);
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return run(text);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { COMMANDS, run, main };
