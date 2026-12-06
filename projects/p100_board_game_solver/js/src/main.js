"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const HANDLERS = {
  INIT: mutations.cmdInit,
  SEED: mutations.cmdSeed,
  ADD: mutations.cmdAdd,
  MOVE: mutations.cmdMove,
  ACT: mutations.cmdAct,
  UNDO: history.cmdUndo,
  QUERY: query.cmdQuery,
  CELLS: query.cmdCells,
  EVAL: ranking.cmdEval,
  RANK: ranking.cmdRank,
  STATS: analytics.cmdStats,
};

function dispatch(state, tokens) {
  const name = parser.commandOf(tokens);
  if (!Object.prototype.hasOwnProperty.call(HANDLERS, name)) {
    return ["ERR UNKNOWN"];
  }
  return HANDLERS[name](state, tokens);
}

function runStream(text, emit) {
  const state = store.newState();
  const lines = text.split("\n");
  let halted = false;
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = parser.tokenize(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (parser.commandOf(tokens) === "QUIT") {
      if (tokens.length !== 1) {
        emit("ERR SYNTAX");
      }
      halted = true;
      break;
    }
    const produced = dispatch(state, tokens);
    for (let row = 0; row < produced.length; row += 1) {
      emit(produced[row]);
    }
  }
  return halted;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  runStream(text, (line) => {
    process.stdout.write(line + "\n");
  });
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { HANDLERS, dispatch, runStream, main };
