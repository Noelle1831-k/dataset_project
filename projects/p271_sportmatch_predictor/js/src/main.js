"use strict";

const fs = require("fs");
const { argCount, parseNonneg, tokenize } = require("./parser");
const { Store } = require("./store");
const { History, historyLines } = require("./history");
const { cmdTeam, cmdFixture, cmdPredict, cmdEval } = require("./mutations");
const { cmdQuery } = require("./query");
const { cmdRank } = require("./ranking");
const { statsReport } = require("./analytics");

const ROUTES = {
  TEAM: cmdTeam,
  FIXTURE: cmdFixture,
  PREDICT: cmdPredict,
  EVAL: cmdEval,
  QUERY: cmdQuery,
  RANK: cmdRank
};

function cmdUndo(tokens, store, hist) {
  if (!argCount(tokens, 0)) {
    return ["ERR ARG_COUNT"];
  }
  const result = hist.undo(store);
  if (result === null) {
    return ["ERR EMPTY_HISTORY"];
  }
  return ["UNDO " + result[0] + " " + result[1]];
}

function cmdStats(tokens, store, hist) {
  if (!argCount(tokens, 0)) {
    return ["ERR ARG_COUNT"];
  }
  return [statsReport(store)];
}

function cmdHistory(tokens, store, hist) {
  if (!argCount(tokens, 1)) {
    return ["ERR ARG_COUNT"];
  }
  const limit = parseNonneg(tokens[1]);
  if (limit === null) {
    return ["ERR BAD_INT"];
  }
  return historyLines(hist, limit);
}

ROUTES.UNDO = cmdUndo;
ROUTES.STATS = cmdStats;
ROUTES.HISTORY = cmdHistory;

function dispatch(tokens, store, hist) {
  const name = tokens[0].toUpperCase();
  const handler = ROUTES[name];
  if (handler === undefined) {
    return ["ERR UNKNOWN_CMD"];
  }
  return handler(tokens, store, hist);
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split("\n");
  const store = new Store();
  const hist = new History();
  for (const raw of lines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const name = tokens[0].toUpperCase();
    if (name === "QUIT" || name === "END" || name === "EXIT") {
      break;
    }
    const out = dispatch(tokens, store, hist);
    for (const line of out) {
      console.log(line);
    }
  }
}

main();
