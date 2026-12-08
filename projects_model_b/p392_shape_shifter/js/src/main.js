"use strict";

const fs = require("fs");
const { LexError, splitLine, parsePairs, checkKeys, parseInteger, parseShape, decodePattern } = require("./lexer");
const { DomainError } = require("./domain");
const { JournalError } = require("./journal");
const { createEngine } = require("./ops");
const { scanRecords, filterRecords, sortRecords, topK } = require("./search");
const { evaluate, renderScore, renderList } = require("./metrics");

function runInit(engine, tokens) {
  const pairs = parsePairs(tokens);
  checkKeys(pairs, ["rows", "cols", "pattern"]);
  const rows = parseInteger(pairs.rows, 1, 6);
  const cols = parseInteger(pairs.cols, 1, 6);
  const cells = decodePattern(pairs.pattern, rows, cols);
  const puzzle = engine.init(rows, cols, cells);
  return ["OK INIT rows=" + rows + " cols=" + cols + " slots=" + puzzle.slots];
}

function runPlace(engine, tokens) {
  const pairs = parsePairs(tokens);
  checkKeys(pairs, ["id", "shape", "x", "y", "rot"]);
  const piece = engine.place(pairs.id, parseShape(pairs.shape),
    parseInteger(pairs.x, 0, 5), parseInteger(pairs.y, 0, 5),
    parseInteger(pairs.rot, 0, 3));
  return ["OK PLACE id=" + piece.id + " pieces=" + engine.registry().size()];
}

function runShift(engine, tokens) {
  const pairs = parsePairs(tokens);
  checkKeys(pairs, ["id", "x", "y", "rot"]);
  const piece = engine.shift(pairs.id, parseInteger(pairs.x, 0, 5),
    parseInteger(pairs.y, 0, 5), parseInteger(pairs.rot, 0, 3));
  return ["OK SHIFT id=" + piece.id + " x=" + piece.x + " y=" + piece.y + " rot=" + piece.rot];
}

function runRemove(engine, tokens) {
  const pairs = parsePairs(tokens);
  checkKeys(pairs, ["id"]);
  const piece = engine.remove(pairs.id);
  return ["OK REMOVE id=" + piece.id + " pieces=" + engine.registry().size()];
}

function runUndo(engine, tokens) {
  const pairs = parsePairs(tokens);
  checkKeys(pairs, [], ["n"]);
  const steps = Object.prototype.hasOwnProperty.call(pairs, "n")
    ? parseInteger(pairs.n, 1, 32) : 1;
  engine.undo(steps);
  return ["OK UNDO restored=" + steps + " pieces=" + engine.registry().size()];
}

function runScore(engine, tokens) {
  const pairs = parsePairs(tokens);
  checkKeys(pairs, []);
  engine.requireBoard();
  const summary = evaluate(scanRecords(engine.registry(), engine.puzzle()),
    engine.registry().size(), engine.puzzle().slots);
  return [renderScore(summary, engine.alert(summary.fit_bp))];
}

function runList(engine, tokens) {
  const pairs = parsePairs(tokens);
  checkKeys(pairs, [], ["shape", "status", "sort", "limit"]);
  engine.requireBoard();
  const shape = Object.prototype.hasOwnProperty.call(pairs, "shape")
    ? parseShape(pairs.shape) : null;
  const status = Object.prototype.hasOwnProperty.call(pairs, "status")
    ? pairs.status.toLowerCase() : null;
  if (status !== null && !["exact", "partial", "mismatch", "off"].includes(status)) {
    throw new LexError("STATUS");
  }
  const mode = Object.prototype.hasOwnProperty.call(pairs, "sort")
    ? pairs.sort.toLowerCase() : "id";
  if (!["id", "fit", "x", "y"].includes(mode)) throw new LexError("SORT");
  const limit = Object.prototype.hasOwnProperty.call(pairs, "limit")
    ? parseInteger(pairs.limit, 1, 64) : null;
  const records = scanRecords(engine.registry(), engine.puzzle());
  const matched = filterRecords(records, shape, status);
  return renderList(topK(sortRecords(matched, mode), limit), matched.length);
}

function dispatch(engine, command, tokens) {
  if (command === "INIT") return { lines: runInit(engine, tokens), stop: false };
  if (command === "PLACE") return { lines: runPlace(engine, tokens), stop: false };
  if (command === "SHIFT") return { lines: runShift(engine, tokens), stop: false };
  if (command === "REMOVE") return { lines: runRemove(engine, tokens), stop: false };
  if (command === "UNDO") return { lines: runUndo(engine, tokens), stop: false };
  if (command === "SCORE") return { lines: runScore(engine, tokens), stop: false };
  if (command === "LIST") return { lines: runList(engine, tokens), stop: false };
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length > 0) throw new LexError("ARG");
    return { lines: [], stop: true };
  }
  throw new LexError("COMMAND");
}

function main() {
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    const line = splitLine(raw);
    if (line.command.length === 0) continue;
    try {
      const result = dispatch(engine, line.command, line.tokens);
      for (const output of result.lines) process.stdout.write(output + "\n");
      if (result.stop) break;
    } catch (error) {
      if (error instanceof LexError || error instanceof DomainError || error instanceof JournalError) {
        process.stdout.write("ERR " + error.code + "\n");
      } else {
        process.stdout.write("ERR INTERNAL\n");
      }
    }
  }
  return 0;
}

if (require.main === module) process.exitCode = main();
module.exports = { dispatch, main };
