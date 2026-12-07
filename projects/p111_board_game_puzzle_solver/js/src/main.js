"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const NO_ARGS = ["UNDO", "SOLVE", "STATE", "COUNT", "EVAL", "STATS"];

function dispatch(toks, board, hist, stats) {
  const cmd = toks[0];
  if (cmd === "INIT") {
    const dims = parser.parseDims(toks.slice(1));
    if (!dims.ok) {
      return ["ERR ARG"];
    }
    return [mutations.doInit(board, hist, stats, dims.rows, dims.cols)];
  }
  if (cmd === "SET") {
    if (toks.length !== 4) {
      return ["ERR ARG"];
    }
    const cell = parser.parseCell(toks.slice(1, 3));
    const val = parser.parseValue(toks, 3);
    if (!cell.ok || !val.ok) {
      return ["ERR ARG"];
    }
    return [mutations.doSet(board, hist, stats, cell.row, cell.col, val.value)];
  }
  if (cmd === "CLICK") {
    if (toks.length !== 3) {
      return ["ERR ARG"];
    }
    const cell = parser.parseCell(toks.slice(1, 3));
    if (!cell.ok) {
      return ["ERR ARG"];
    }
    return [mutations.doClick(board, hist, stats, cell.row, cell.col)];
  }
  if (NO_ARGS.indexOf(cmd) >= 0 && toks.length !== 1) {
    return ["ERR ARG"];
  }
  if (!board.active) {
    return ["ERR STATE"];
  }
  if (cmd === "UNDO") {
    return [mutations.doUndo(board, hist, stats)];
  }
  if (cmd === "SOLVE") {
    stats.solves += 1;
    return ranking.solveReport(board);
  }
  if (cmd === "STATE") {
    return query.renderState(board);
  }
  if (cmd === "COUNT") {
    return [query.countReport(board)];
  }
  if (cmd === "EVAL") {
    return [analytics.evalReport(board)];
  }
  if (cmd === "STATS") {
    return [analytics.statsReport(board, hist, stats)];
  }
  return ["ERR CMD"];
}

function run() {
  const board = new store.Board();
  const hist = new history.History();
  const stats = new analytics.Stats();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (const line of lines) {
    const toks = parser.tokenize(line);
    if (toks.length === 0) {
      continue;
    }
    if (toks[0] === "QUIT") {
      if (toks.length !== 1) {
        console.log("ERR ARG");
        continue;
      }
      break;
    }
    for (const outLine of dispatch(toks, board, hist, stats)) {
      console.log(outLine);
    }
  }
}

run();
