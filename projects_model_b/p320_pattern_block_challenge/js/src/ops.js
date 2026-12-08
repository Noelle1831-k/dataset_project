"use strict";
// Stateful mutation services with validation and snapshot boundaries.

const { LexError, needEnum, needInt } = require("./lexer");
const { KIND_AREA, footprint, isFit, levelShape, makeBlock } = require("./domain");
const { capture, undo } = require("./journal");

const ID_MAX = 99999;

function ensureInit(game) {
  if (!game.initialized) throw new LexError("NO_INIT");
}

function actionInit(game, args) {
  const level = needInt(args, "level");
  if (level < 1 || level > 18) throw new LexError("BOUNDS");
  const shape = levelShape(level);
  game.level = level;
  game.rows = shape.rows;
  game.cols = shape.cols;
  game.initialized = true;
  game.registry.clear();
  game.journal.clear();
  return "OK INIT level=" + level + " rows=" + game.rows + " cols=" + game.cols +
    " target=" + (game.rows * game.cols) + " blocks=0 coverage=0";
}

function actionPlace(game, args) {
  ensureInit(game);
  const id = needInt(args, "id");
  const kind = needEnum(args, "kind", Object.keys(KIND_AREA));
  const rot = needInt(args, "rot");
  const row = needInt(args, "row");
  const col = needInt(args, "col");
  if (id < 1 || id > ID_MAX || rot < 0 || rot > 3) throw new LexError("BOUNDS");
  if (row < 0 || col < 0 || row > 99 || col > 99) throw new LexError("BOUNDS");
  if (game.registry.has(id)) throw new LexError("DUP");
  const cells = footprint(kind, rot, row, col);
  if (!isFit(cells, game.rows, game.cols)) throw new LexError("BOUNDS");
  if (cells.some((cell) => game.registry.occupied().has(cell[0] + "," + cell[1]))) {
    throw new LexError("OCCUPIED");
  }
  game.journal.push(capture(game));
  const block = makeBlock(id, kind, rot, row, col);
  game.registry.add(block);
  return "OK PLACE id=" + id + " kind=" + kind + " rot=" + rot + " row=" + row +
    " col=" + col + " area=" + block.area + " coverage=" + game.registry.coverage() +
    " target=" + (game.rows * game.cols);
}

function actionMove(game, args) {
  ensureInit(game);
  const id = needInt(args, "id");
  const row = needInt(args, "row");
  const col = needInt(args, "col");
  const block = game.registry.find(id);
  if (block === undefined || block.status !== "placed") throw new LexError("NOT_FOUND");
  const rot = Object.prototype.hasOwnProperty.call(args, "rot") ? needInt(args, "rot") : block.rot;
  if (rot < 0 || rot > 3 || row < 0 || col < 0 || row > 99 || col > 99) {
    throw new LexError("BOUNDS");
  }
  const cells = footprint(block.kind, rot, row, col);
  if (!isFit(cells, game.rows, game.cols)) throw new LexError("BOUNDS");
  const occupied = game.registry.occupied(id);
  if (cells.some((cell) => occupied.has(cell[0] + "," + cell[1]))) {
    throw new LexError("OCCUPIED");
  }
  game.journal.push(capture(game));
  block.rot = rot;
  block.row = row;
  block.col = col;
  return "OK MOVE id=" + id + " kind=" + block.kind + " rot=" + rot + " row=" + row +
    " col=" + col + " coverage=" + game.registry.coverage() +
    " target=" + (game.rows * game.cols);
}

function actionRemove(game, args) {
  ensureInit(game);
  const id = needInt(args, "id");
  const block = game.registry.find(id);
  if (block === undefined || block.status !== "placed") throw new LexError("NOT_FOUND");
  game.journal.push(capture(game));
  block.status = "removed";
  return "OK REMOVE id=" + id + " status=removed coverage=" + game.registry.coverage() +
    " target=" + (game.rows * game.cols);
}

module.exports = { actionInit, actionPlace, actionMove, actionRemove, undo };
