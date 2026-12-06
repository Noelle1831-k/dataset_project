"use strict";

const fs = require("fs");

const { Game } = require("./store");
const { splitLine, upperToken } = require("./parser");
const { cmdInit, cmdMove, cmdSet } = require("./mutations");
const { cmdUndo } = require("./history");
const { cmdState } = require("./ranking");
const { cmdQuery } = require("./query");
const { cmdEval, cmdStats } = require("./analytics");

function buildTable() {
  return {
    INIT: cmdInit,
    SET: cmdSet,
    MOVE: cmdMove,
    UNDO: cmdUndo,
    EVAL: cmdEval,
    STATE: cmdState,
    QUERY: cmdQuery,
    STATS: cmdStats,
  };
}

function runStream(text, table) {
  const handlers = table || buildTable();
  const game = new Game();
  const emitted = [];
  const rows = text.split("\n");
  for (const raw of rows) {
    const tokens = splitLine(raw);
    if (tokens.length === 0) {
      continue;
    }
    const verb = upperToken(tokens[0]);
    if (verb === "QUIT") {
      break;
    }
    const handler = handlers[verb];
    if (handler === undefined) {
      emitted.push("ERR UNKNOWN_CMD");
      continue;
    }
    const lines = handler(game, tokens);
    for (const line of lines) {
      emitted.push(line);
    }
  }
  return emitted;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = runStream(text, null);
  for (const line of output) {
    console.log(line);
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { buildTable, runStream };
