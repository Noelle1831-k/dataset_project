"use strict";

const fs = require("fs");
const P = require("./parser");
const S = require("./store");
const M = require("./mutations");
const H = require("./history");
const Q = require("./query");
const R = require("./ranking");
const A = require("./analytics");

const SCENARIO_MIN = 1;
const SCENARIO_MAX = 5;
const KNOWN_VERBS = new Set([
  "INIT", "PLACE", "MOVE", "UNDO", "QUERY", "PATH", "RANK", "STATS", "QUIT",
]);

function handleInit(board, hist, tokens) {
  const args = P.parseArgs(tokens.slice(1), 3);
  if (args === null) {
    return "ERR ARGS";
  }
  const scenario = args[0];
  const rows = args[1];
  const cols = args[2];
  if (scenario < SCENARIO_MIN || scenario > SCENARIO_MAX) {
    return "ERR RANGE";
  }
  if (!P.validDimension(rows, P.MAX_ROWS)) {
    return "ERR RANGE";
  }
  if (!P.validDimension(cols, P.MAX_COLS)) {
    return "ERR RANGE";
  }
  S.initBoard(board, scenario, rows, cols);
  hist.clear();
  return "OK INIT " + scenario + " " + rows + " " + cols + " " + board.energy;
}

function dispatch(board, hist, tokens) {
  const verb = P.verbOf(tokens);
  if (!KNOWN_VERBS.has(verb)) {
    return "ERR CMD";
  }
  if (verb === "INIT") {
    return handleInit(board, hist, tokens);
  }
  if (!S.isActive(board)) {
    return "ERR NOINIT";
  }
  if (verb === "PLACE") {
    const args = P.parseArgs(tokens.slice(1), 3);
    if (args === null) {
      return "ERR ARGS";
    }
    return M.doPlace(board, hist, args[0], args[1], args[2]);
  }
  if (verb === "MOVE") {
    const args = P.parseArgs(tokens.slice(1), 2);
    if (args === null) {
      return "ERR ARGS";
    }
    return M.doMove(board, hist, args[0], args[1]);
  }
  if (verb === "UNDO") {
    if (tokens.length !== 1) {
      return "ERR ARGS";
    }
    return hist.undo(board);
  }
  if (verb === "QUERY") {
    const args = P.parseArgs(tokens.slice(1), 4);
    if (args === null) {
      return "ERR ARGS";
    }
    return Q.rangeQuery(board, args[0], args[1], args[2], args[3]);
  }
  if (verb === "PATH") {
    const args = P.parseArgs(tokens.slice(1), 2);
    if (args === null) {
      return "ERR ARGS";
    }
    return Q.shortestPath(board, args[0], args[1]);
  }
  if (verb === "RANK") {
    const args = P.parseArgs(tokens.slice(1), 1);
    if (args === null) {
      return "ERR ARGS";
    }
    return R.rankQuery(board, args[0]);
  }
  if (tokens.length !== 1) {
    return "ERR ARGS";
  }
  return A.statsLine(board);
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  const board = S.createBoard();
  const hist = new H.History();
  const replies = [];
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = P.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (P.verbOf(tokens) === "QUIT") {
      break;
    }
    replies.push(dispatch(board, hist, tokens));
  }
  let text = "";
  for (let i = 0; i < replies.length; i += 1) {
    text += replies[i] + "\n";
  }
  process.stdout.write(text);
}

main();
