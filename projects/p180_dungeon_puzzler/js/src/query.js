"use strict";

const parser = require("./parser");

function select(store, roomFilter, kindFilter, minDiff) {
  const picked = [];
  for (let i = 0; i < store.puzzles.length; i += 1) {
    const puzzle = store.puzzles[i];
    if (puzzle.difficulty < minDiff) {
      continue;
    }
    if (roomFilter !== 0 && puzzle.room !== roomFilter) {
      continue;
    }
    if (kindFilter !== "ALL" && puzzle.kind !== kindFilter) {
      continue;
    }
    picked.push(puzzle);
  }
  return picked;
}

function doQuery(store, tok) {
  if (!store.ready) {
    return ["ERR INIT"];
  }
  if (tok.length < 3 || tok.length > 4) {
    return ["ERR ARG"];
  }
  let roomFilter = 0;
  if (tok[1] !== "ALL") {
    const room = parser.parseRoom(tok[1], store.rooms);
    if (!room.ok) {
      return ["ERR RANGE"];
    }
    roomFilter = room.value;
  }
  let kindFilter = "ALL";
  if (tok[2] !== "ALL") {
    if (!parser.isKind(tok[2])) {
      return ["ERR KIND"];
    }
    kindFilter = tok[2];
  }
  let minDiff = 0;
  if (tok.length === 4) {
    const diff = parser.toIntRange(tok[3], 0, 100);
    if (!diff.ok) {
      return ["ERR RANGE"];
    }
    minDiff = diff.value;
  }
  const picked = select(store, roomFilter, kindFilter, minDiff);
  const lines = ["COUNT " + String(picked.length)];
  for (let i = 0; i < picked.length; i += 1) {
    const p = picked[i];
    lines.push("PUZZLE " + String(p.pid) + " " + String(p.room) + " " + p.kind + " " +
      String(p.difficulty) + " " + String(p.reward) + " " + String(p.hints) + " " +
      String(p.solved));
  }
  lines.push("END " + String(picked.length));
  return lines;
}

module.exports = { select, doQuery };
