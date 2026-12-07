"use strict";

const fs = require("fs");
const parser = require("./parser");
const { History } = require("./history");
const mutations = require("./mutations");
const queryMod = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

class Engine {
  constructor() {
    this.board = null;
    this.journal = new History();
    this.errors = 0;
    this.commands = 0;
  }

  emit(lines) {
    for (const line of lines) {
      console.log(line);
    }
  }

  fail(code) {
    this.errors += 1;
    this.emit(["ERR " + code]);
  }

  runLine(line) {
    const { cmd, args } = parser.tokenize(line);
    if (cmd === null) {
      return true;
    }
    this.commands += 1;
    if (cmd === "QUIT") {
      return false;
    }
    if (cmd === "INIT") {
      this.cmdInit(args);
    } else if (cmd === "PLACE") {
      this.cmdPlace(args);
    } else if (cmd === "ROTATE") {
      this.cmdRotate(args);
    } else if (cmd === "HINT") {
      this.cmdHint(args);
    } else if (cmd === "UNDO") {
      this.cmdUndo(args);
    } else if (cmd === "STATE") {
      this.cmdState(args);
    } else if (cmd === "QUERY") {
      this.cmdQuery(args);
    } else if (cmd === "STATS") {
      this.cmdStats(args);
    } else {
      this.fail("BADCMD");
    }
    return true;
  }

  ready() {
    return this.board !== null;
  }

  cmdInit(args) {
    if (!parser.expectCount(args, 2)) {
      this.fail("ARGS");
      return;
    }
    const rows = parser.parsePositive(args[0]);
    const cols = parser.parsePositive(args[1]);
    if (rows === null || cols === null) {
      this.fail("ARGS");
      return;
    }
    if (rows > 40 || cols > 40) {
      this.fail("RANGE");
      return;
    }
    this.board = mutations.doInit(this.journal, rows, cols);
    this.emit(["OK INIT " + rows * cols]);
  }

  cmdPlace(args) {
    if (!this.ready()) {
      this.fail("NOINIT");
      return;
    }
    if (!parser.expectCount(args, 4)) {
      this.fail("ARGS");
      return;
    }
    const pid = parser.parsePositive(args[0]);
    const row = parser.toInt(args[1], null);
    const col = parser.toInt(args[2], null);
    if (pid === null || row === null || col === null || !parser.isInt(args[3])) {
      this.fail("ARGS");
      return;
    }
    const rot = parser.parseRotation(args[3]);
    if (rot === null) {
      this.fail("ROT");
      return;
    }
    const result = mutations.doPlace(this.board, this.journal, pid, row, col, rot);
    if (!result.ok) {
      this.fail(result.code);
      return;
    }
    this.emit(["OK PLACE " + result.payload.join(" ")]);
  }

  cmdRotate(args) {
    if (!this.ready()) {
      this.fail("NOINIT");
      return;
    }
    if (!parser.expectCount(args, 2)) {
      this.fail("ARGS");
      return;
    }
    const pid = parser.parsePositive(args[0]);
    if (pid === null || !parser.isInt(args[1])) {
      this.fail("ARGS");
      return;
    }
    const delta = parser.parseDelta(args[1]);
    if (delta === null) {
      this.fail("ROT");
      return;
    }
    const result = mutations.doRotate(this.board, this.journal, pid, delta);
    if (!result.ok) {
      this.fail(result.code);
      return;
    }
    this.emit(["OK ROTATE " + result.payload.join(" ")]);
  }

  cmdHint(args) {
    if (!this.ready()) {
      this.fail("NOINIT");
      return;
    }
    if (!parser.expectCount(args, 1)) {
      this.fail("ARGS");
      return;
    }
    const pid = parser.parsePositive(args[0]);
    if (pid === null) {
      this.fail("ARGS");
      return;
    }
    const result = mutations.doHint(this.board, this.journal, pid);
    if (!result.ok) {
      this.fail(result.code);
      return;
    }
    this.emit(["OK HINT " + result.payload.join(" ")]);
  }

  cmdUndo(args) {
    if (!this.ready()) {
      this.fail("NOINIT");
      return;
    }
    if (!parser.expectCount(args, 1)) {
      this.fail("ARGS");
      return;
    }
    const count = parser.parsePositive(args[0]);
    if (count === null) {
      this.fail(parser.isInt(args[0]) ? "RANGE" : "ARGS");
      return;
    }
    const reverted = this.journal.replay(this.board, mutations, count);
    this.emit(["OK UNDO " + reverted]);
  }

  cmdState(args) {
    if (!this.ready()) {
      this.fail("NOINIT");
      return;
    }
    if (args.length !== 0) {
      this.fail("ARGS");
      return;
    }
    this.emit(analytics.renderBoard(this.board));
  }

  cmdStats(args) {
    if (!this.ready()) {
      this.fail("NOINIT");
      return;
    }
    if (args.length !== 0) {
      this.fail("ARGS");
      return;
    }
    this.emit(analytics.formatStats(this.board, ranking));
  }

  cmdQuery(args) {
    if (!this.ready()) {
      this.fail("NOINIT");
      return;
    }
    if (args.length < 1) {
      this.fail("ARGS");
      return;
    }
    const kind = args[0].toUpperCase();
    const rest = args.slice(1);
    if (kind === "SLOT") {
      this.querySlot(rest);
    } else if (kind === "PIECE") {
      this.queryPiece(rest);
    } else if (kind === "CORRECT") {
      this.queryScalar(rest, queryMod.queryCorrect, "CORRECT");
    } else if (kind === "EMPTY") {
      this.queryScalar(rest, queryMod.queryEmpty, "EMPTY");
    } else if (kind === "ROW") {
      this.queryRow(rest);
    } else if (kind === "COL") {
      this.queryCol(rest);
    } else if (kind === "MISROT") {
      this.queryMisrot(rest);
    } else if (kind === "NEIGH") {
      this.queryNeigh(rest);
    } else if (kind === "ORDER") {
      this.queryOrder(rest);
    } else if (kind === "TOP") {
      this.queryTop(rest);
    } else {
      this.fail("BADCMD");
    }
  }

  queryScalar(rest, func, label) {
    if (rest.length !== 0) {
      this.fail("ARGS");
      return;
    }
    const result = func(this.board);
    if (!result.ok) {
      this.fail(result.code);
      return;
    }
    this.emit(["OK QUERY " + label + " " + result.payload]);
  }

  querySlot(rest) {
    if (rest.length !== 2) {
      this.fail("ARGS");
      return;
    }
    const row = parser.toInt(rest[0], null);
    const col = parser.toInt(rest[1], null);
    if (row === null || col === null) {
      this.fail("ARGS");
      return;
    }
    const result = queryMod.querySlot(this.board, row, col);
    if (!result.ok) {
      this.fail(result.code);
      return;
    }
    const token = result.payload[2] === 0 ? "." : String(result.payload[2]);
    this.emit(["OK QUERY SLOT " + result.payload[0] + " " + result.payload[1] + " " + token]);
  }

  queryPiece(rest) {
    if (rest.length !== 1) {
      this.fail("ARGS");
      return;
    }
    const pid = parser.parsePositive(rest[0]);
    if (pid === null) {
      this.fail("ARGS");
      return;
    }
    const result = queryMod.queryPiece(this.board, pid);
    if (!result.ok) {
      this.fail(result.code);
      return;
    }
    this.emit(["OK QUERY PIECE " + result.payload.join(" ")]);
  }

  queryRow(rest) {
    if (rest.length !== 1) {
      this.fail("ARGS");
      return;
    }
    const row = parser.toInt(rest[0], null);
    if (row === null) {
      this.fail("ARGS");
      return;
    }
    const result = queryMod.queryRow(this.board, row);
    if (!result.ok) {
      this.fail(result.code);
      return;
    }
    this.emit(["OK QUERY ROW " + result.payload[0] + " " + result.payload[1] + "/" + result.payload[2]]);
  }

  queryCol(rest) {
    if (rest.length !== 1) {
      this.fail("ARGS");
      return;
    }
    const col = parser.toInt(rest[0], null);
    if (col === null) {
      this.fail("ARGS");
      return;
    }
    const result = queryMod.queryCol(this.board, col);
    if (!result.ok) {
      this.fail(result.code);
      return;
    }
    this.emit(["OK QUERY COL " + result.payload[0] + " " + result.payload[1] + "/" + result.payload[2]]);
  }

  queryMisrot(rest) {
    if (rest.length !== 0) {
      this.fail("ARGS");
      return;
    }
    const found = queryMod.scanMisrotated(this.board);
    if (found.length === 0) {
      this.emit(["OK QUERY MISROT 0"]);
      return;
    }
    this.emit(["OK QUERY MISROT " + found.length + " " + found.join(" ")]);
  }

  queryNeigh(rest) {
    if (rest.length !== 2) {
      this.fail("ARGS");
      return;
    }
    const row = parser.toInt(rest[0], null);
    const col = parser.toInt(rest[1], null);
    if (row === null || col === null) {
      this.fail("ARGS");
      return;
    }
    if (this.board.indexOf(row, col) < 0) {
      this.fail("RANGE");
      return;
    }
    let occupied = 0;
    for (const cell of queryMod.scanNeighbours(this.board, row, col)) {
      if (cell[2] !== 0) {
        occupied += 1;
      }
    }
    this.emit(["OK QUERY NEIGH " + occupied]);
  }

  queryOrder(rest) {
    if (rest.length !== 0) {
      this.fail("ARGS");
      return;
    }
    const ordered = ranking.orderedPieces(this.board);
    this.emit(["OK QUERY ORDER " + ordered.join(" ")]);
  }

  queryTop(rest) {
    if (rest.length !== 1) {
      this.fail("ARGS");
      return;
    }
    const limit = parser.parseNonneg(rest[0]);
    if (limit === null) {
      this.fail("ARGS");
      return;
    }
    const kept = ranking.topKByRotation(this.board, limit);
    if (kept.length === 0) {
      this.emit(["OK QUERY TOP -"]);
      return;
    }
    this.emit(["OK QUERY TOP " + kept.join(" ")]);
  }
}

function main() {
  const engine = new Engine();
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (err) {
    text = "";
  }
  const lines = text.split("\n");
  for (const raw of lines) {
    if (!engine.runLine(raw)) {
      break;
    }
  }
  return 0;
}

process.exitCode = main();
