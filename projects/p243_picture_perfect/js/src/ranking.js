"use strict";

const { parseIntStrict } = require("./parser");

function err(code) {
  return "ERR " + code;
}

function computeFit(store, piece) {
  if (piece.pr < 0) {
    return 0;
  }
  const dist = Math.abs(piece.pr - piece.trow) + Math.abs(piece.pc - piece.tcol);
  let pos = 40 - 8 * dist;
  if (pos < 0) {
    pos = 0;
  }
  let fit = pos;
  if (piece.rot === piece.base) {
    fit += 20;
  }
  const dirs = [[-1, 0], [1, 0], [0, -1], [0, 1]];
  for (const pair of dirs) {
    const nr = piece.pr + pair[0];
    const nc = piece.pc + pair[1];
    if (!store.inBounds(nr, nc)) {
      continue;
    }
    const oid = store.occupant(nr, nc);
    if (oid === null || oid === piece.pid) {
      continue;
    }
    const other = store.pieces.get(oid);
    if (other === undefined) {
      continue;
    }
    const diff = Math.abs(piece.tone - other.tone);
    if (diff === 0) {
      fit += 10;
    } else if (diff <= 5) {
      fit += 4;
    }
  }
  return fit;
}

function cmdFit(store, tokens) {
  if (tokens.length !== 2) {
    return [err("ARGS")];
  }
  if (!store.initialized) {
    return [err("NO_BOARD")];
  }
  const piece = store.pieces.get(tokens[1]);
  if (piece === undefined) {
    return [err("NO_PIECE")];
  }
  return ["FIT " + piece.pid + " " + computeFit(store, piece)];
}

function cmdRank(store, tokens) {
  if (tokens.length !== 2) {
    return [err("ARGS")];
  }
  if (!store.initialized) {
    return [err("NO_BOARD")];
  }
  const limit = parseIntStrict(tokens[1]);
  if (limit === null) {
    return [err("ARGS")];
  }
  if (limit < 1) {
    return [err("RANGE")];
  }
  const rows = [];
  for (const piece of store.pieces.values()) {
    rows.push({ fit: computeFit(store, piece), pid: piece.pid });
  }
  rows.sort(function (a, b) {
    if (b.fit !== a.fit) {
      return b.fit - a.fit;
    }
    if (a.pid < b.pid) {
      return -1;
    }
    if (a.pid > b.pid) {
      return 1;
    }
    return 0;
  });
  const capped = rows.slice(0, limit);
  const lines = capped.map((entry, index) =>
    "RANK " + (index + 1) + " " + entry.pid + " " + entry.fit);
  lines.push("END " + capped.length);
  return lines;
}

module.exports = { computeFit, cmdFit, cmdRank };
