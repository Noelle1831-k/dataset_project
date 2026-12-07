"use strict";

const { InputError } = require("./lexer");
const { ANY, STAGED, PLAYED } = require("./domain");

const MAX_PIECES = 1000;

function createRegistry() {
  let rows = 0;
  let cols = 0;
  const items = new Map();
  const order = [];
  const cells = new Map();

  function reset(nextRows, nextCols) {
    rows = nextRows;
    cols = nextCols;
    items.clear();
    order.length = 0;
    cells.clear();
  }

  function add(piece) {
    if (items.has(piece.id)) {
      throw new InputError("DUP_ID");
    }
    if (order.length >= MAX_PIECES) {
      throw new InputError("CAPACITY");
    }
    items.set(piece.id, piece);
    order.push(piece.id);
  }

  function find(pieceId) {
    return items.get(pieceId);
  }

  function pieces() {
    return order.map((pieceId) => items.get(pieceId));
  }

  function cellOwner(x, y) {
    return cells.get(`${x},${y}`);
  }

  function reserve(piece) {
    const key = `${piece.x},${piece.y}`;
    if (cells.has(key)) {
      throw new InputError("OCCUPIED");
    }
    piece.status = PLAYED;
    cells.set(key, piece.id);
  }

  function release(piece) {
    const key = `${piece.x},${piece.y}`;
    if (cells.get(key) === piece.id) {
      cells.delete(key);
    }
    piece.status = STAGED;
    piece.playedTick = 0;
  }

  function statusCount(status) {
    if (status === ANY) {
      return order.length;
    }
    return pieces().filter((piece) => piece.status === status).length;
  }

  function playedCount() {
    return cells.size;
  }

  function dimensions() {
    return { rows, cols };
  }

  return {
    reset,
    add,
    find,
    pieces,
    cellOwner,
    reserve,
    release,
    statusCount,
    playedCount,
    dimensions,
  };
}

module.exports = { createRegistry, MAX_PIECES };
