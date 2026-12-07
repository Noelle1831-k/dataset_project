"use strict";

const { parseIntStrict } = require("./parser");
const { computeFit } = require("./ranking");

function err(code) {
  return "ERR " + code;
}

function pieceLine(piece) {
  return "PIECE " + piece.pid + " " + piece.trow + " " + piece.tcol + " " +
    piece.base + " " + piece.rot + " " + piece.tone + " " +
    piece.pr + " " + piece.pc;
}

function sortById(items) {
  return items.sort(function (a, b) {
    if (a.pid < b.pid) {
      return -1;
    }
    if (a.pid > b.pid) {
      return 1;
    }
    return 0;
  });
}

function cmdList(store, tokens) {
  if (tokens.length !== 2) {
    return [err("ARGS")];
  }
  if (!store.initialized) {
    return [err("NO_BOARD")];
  }
  const mode = tokens[1];
  let chosen = [];
  if (mode === "ALL") {
    chosen = Array.from(store.pieces.values());
  } else if (mode === "PLACED") {
    chosen = Array.from(store.pieces.values()).filter((p) => p.pr >= 0);
  } else if (mode === "UNPLACED") {
    chosen = Array.from(store.pieces.values()).filter((p) => p.pr < 0);
  } else {
    return [err("MODE")];
  }
  chosen = sortById(chosen);
  const lines = chosen.map(pieceLine);
  lines.push("END " + chosen.length);
  return lines;
}

function queryTone(store, tokens) {
  if (tokens.length !== 4) {
    return [err("ARGS")];
  }
  const lo = parseIntStrict(tokens[2]);
  const hi = parseIntStrict(tokens[3]);
  if (lo === null || hi === null) {
    return [err("ARGS")];
  }
  if (lo < 0 || lo > 99 || hi < 0 || hi > 99 || lo > hi) {
    return [err("RANGE")];
  }
  let chosen = Array.from(store.pieces.values()).filter((p) => p.tone >= lo && p.tone <= hi);
  chosen = sortById(chosen);
  const lines = chosen.map(pieceLine);
  lines.push("END " + chosen.length);
  return lines;
}

function queryRow(store, tokens) {
  if (tokens.length !== 3) {
    return [err("ARGS")];
  }
  const row = parseIntStrict(tokens[2]);
  if (row === null) {
    return [err("ARGS")];
  }
  if (row < 0 || row >= store.rows) {
    return [err("RANGE")];
  }
  let chosen = Array.from(store.pieces.values()).filter((p) => p.trow === row);
  chosen = sortById(chosen);
  const lines = chosen.map(pieceLine);
  lines.push("END " + chosen.length);
  return lines;
}

function queryFit(store, tokens) {
  if (tokens.length !== 3) {
    return [err("ARGS")];
  }
  const minimum = parseIntStrict(tokens[2]);
  if (minimum === null) {
    return [err("ARGS")];
  }
  const rows = [];
  for (const piece of store.pieces.values()) {
    const fit = computeFit(store, piece);
    if (fit >= minimum) {
      rows.push({ fit: fit, pid: piece.pid });
    }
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
  const lines = rows.map((entry) => "PIECE " + entry.pid + " " + entry.fit);
  lines.push("END " + rows.length);
  return lines;
}

function querySlot(store, tokens) {
  if (tokens.length !== 4) {
    return [err("ARGS")];
  }
  const row = parseIntStrict(tokens[2]);
  const col = parseIntStrict(tokens[3]);
  if (row === null || col === null) {
    return [err("ARGS")];
  }
  if (row < 0 || row >= store.rows || col < 0 || col >= store.cols) {
    return [err("RANGE")];
  }
  const oid = store.occupant(row, col);
  if (oid === null) {
    return ["SLOT " + row + " " + col + " -"];
  }
  return ["SLOT " + row + " " + col + " " + oid];
}

function cmdQuery(store, tokens) {
  if (tokens.length < 2) {
    return [err("ARGS")];
  }
  if (!store.initialized) {
    return [err("NO_BOARD")];
  }
  const mode = tokens[1];
  if (mode === "TONE") {
    return queryTone(store, tokens);
  }
  if (mode === "ROW") {
    return queryRow(store, tokens);
  }
  if (mode === "FIT") {
    return queryFit(store, tokens);
  }
  if (mode === "SLOT") {
    return querySlot(store, tokens);
  }
  return [err("MODE")];
}

module.exports = { cmdList, cmdQuery };
