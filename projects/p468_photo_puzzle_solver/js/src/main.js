"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const storeModule = require("./store");

function handleAdd(store, tokens) {
  if (tokens.length !== 6) {
    return "ERR ARGS";
  }
  const puzzleId = tokens[1];
  const category = tokens[2];
  if (!parser.validId(puzzleId) || !parser.validCategory(category)) {
    return "ERR ARG";
  }
  const rows = parser.toInt(tokens[3]);
  const cols = parser.toInt(tokens[4]);
  const seed = parser.toInt(tokens[5]);
  if (!parser.inRange(rows, 1, storeModule.MAX_SIDE)) {
    return "ERR ARG";
  }
  if (!parser.inRange(cols, 1, storeModule.MAX_SIDE)) {
    return "ERR ARG";
  }
  if (rows * cols > storeModule.MAX_CELLS) {
    return "ERR DOMAIN";
  }
  if (!parser.inRange(seed, 0, 1000000)) {
    return "ERR ARG";
  }
  if (store.exists(puzzleId)) {
    return "ERR EXISTS";
  }
  const puzzle = new storeModule.Puzzle(puzzleId, category, rows, cols, seed);
  store.add(puzzle);
  return `ADD ${puzzleId} ${puzzle.n} ${analytics.completionPct(puzzle)}`;
}

function handleSwap(store, tokens) {
  if (tokens.length !== 4) {
    return "ERR ARGS";
  }
  const puzzle = store.get(tokens[1]);
  if (puzzle === null) {
    return "ERR NOT_FOUND";
  }
  const first = parser.toInt(tokens[2]);
  const second = parser.toInt(tokens[3]);
  if (!parser.inRange(first, 0, puzzle.n - 1)) {
    return "ERR RANGE";
  }
  if (!parser.inRange(second, 0, puzzle.n - 1)) {
    return "ERR RANGE";
  }
  if (first === second) {
    return "ERR SAME";
  }
  mutations.swapSlots(puzzle, first, second);
  return `SWAP ${puzzle.id} ${analytics.completionPct(puzzle)}`;
}

function handleRotate(store, tokens) {
  if (tokens.length !== 4) {
    return "ERR ARGS";
  }
  const puzzle = store.get(tokens[1]);
  if (puzzle === null) {
    return "ERR NOT_FOUND";
  }
  const slot = parser.toInt(tokens[2]);
  const degrees = parser.toInt(tokens[3]);
  if (!parser.inRange(slot, 0, puzzle.n - 1)) {
    return "ERR RANGE";
  }
  if (degrees !== 90 && degrees !== 180 && degrees !== 270) {
    return "ERR ARG";
  }
  mutations.rotatePiece(puzzle, slot, degrees);
  return `ROTATE ${puzzle.id} ${analytics.completionPct(puzzle)}`;
}

function handleHint(store, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARGS";
  }
  const puzzle = store.get(tokens[1]);
  if (puzzle === null) {
    return "ERR NOT_FOUND";
  }
  const hint = mutations.findHint(puzzle);
  if (hint.kind === "rotate") {
    return `HINT ROTATE ${hint.first} ${hint.gain}`;
  }
  if (hint.kind === "swap") {
    return `HINT SWAP ${hint.first} ${hint.second} ${hint.gain}`;
  }
  return "HINT NONE";
}

function handleSolve(store, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARGS";
  }
  const puzzle = store.get(tokens[1]);
  if (puzzle === null) {
    return "ERR NOT_FOUND";
  }
  const moves = mutations.solvePuzzle(puzzle);
  return `SOLVE ${puzzle.id} ${moves} ${analytics.completionPct(puzzle)}`;
}

function handleUndo(store, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARGS";
  }
  const puzzle = store.get(tokens[1]);
  if (puzzle === null) {
    return "ERR NOT_FOUND";
  }
  const steps = parser.toInt(tokens[2]);
  if (!parser.inRange(steps, 0, 100000)) {
    return "ERR ARG";
  }
  if (steps > puzzle.history.length) {
    return "ERR RANGE";
  }
  history.undo(puzzle, steps);
  return `UNDO ${puzzle.id} ${steps} ${analytics.completionPct(puzzle)}`;
}

function handleList(store, tokens) {
  if (tokens.length !== 2 && tokens.length !== 3) {
    return "ERR ARGS";
  }
  const category = tokens[1];
  if (category !== "*" && !parser.validCategory(category)) {
    return "ERR ARG";
  }
  let limit = null;
  if (tokens.length === 3) {
    limit = parser.toInt(tokens[2]);
    if (!parser.inRange(limit, 0, 100)) {
      return "ERR ARG";
    }
  }
  return query.listLines(store, category, limit).join("\n");
}

function handleStats(store, tokens) {
  if (tokens.length !== 1) {
    return "ERR ARGS";
  }
  return analytics.statsLine(store);
}

function dispatch(store, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0 || tokens[0] === "") {
    return null;
  }
  const command = tokens[0];
  if (command === "ADD") {
    return handleAdd(store, tokens);
  }
  if (command === "SWAP") {
    return handleSwap(store, tokens);
  }
  if (command === "ROTATE") {
    return handleRotate(store, tokens);
  }
  if (command === "HINT") {
    return handleHint(store, tokens);
  }
  if (command === "SOLVE") {
    return handleSolve(store, tokens);
  }
  if (command === "UNDO") {
    return handleUndo(store, tokens);
  }
  if (command === "LIST") {
    return handleList(store, tokens);
  }
  if (command === "STATS") {
    return handleStats(store, tokens);
  }
  return "ERR UNKNOWN_CMD";
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split(/\r?\n/);
  const store = new storeModule.Store();
  const output = [];
  for (const raw of lines) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    const tokens = parser.tokenize(line);
    if (tokens[0] === "QUIT") {
      break;
    }
    const result = dispatch(store, line);
    if (result !== null) {
      output.push(result);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, handleAdd, handleList };
