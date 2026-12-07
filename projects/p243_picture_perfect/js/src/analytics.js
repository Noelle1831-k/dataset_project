"use strict";

const { computeFit } = require("./ranking");

function err(code) {
  return "ERR " + code;
}

function cmdEval(store, tokens) {
  if (tokens.length !== 1) {
    return [err("ARGS")];
  }
  if (!store.initialized) {
    return [err("NO_BOARD")];
  }
  let total = 0;
  let placed = 0;
  let correct = 0;
  let best = 0;
  for (const piece of store.pieces.values()) {
    if (piece.pr < 0) {
      continue;
    }
    const fit = computeFit(store, piece);
    total += fit;
    placed += 1;
    if (fit > best) {
      best = fit;
    }
    if (piece.pr === piece.trow && piece.pc === piece.tcol && piece.rot === piece.base) {
      correct += 1;
    }
  }
  return ["EVAL " + total + " " + placed + " " + correct + " " + best];
}

function cmdStats(store, tokens) {
  if (tokens.length !== 1) {
    return [err("ARGS")];
  }
  if (!store.initialized) {
    return [err("NO_BOARD")];
  }
  const fits = [];
  let correct = 0;
  const rotCounts = [0, 0, 0, 0];
  for (const piece of store.pieces.values()) {
    rotCounts[piece.rot] += 1;
    if (piece.pr < 0) {
      continue;
    }
    const fit = computeFit(store, piece);
    fits.push(fit);
    if (piece.pr === piece.trow && piece.pc === piece.tcol && piece.rot === piece.base) {
      correct += 1;
    }
  }
  fits.sort((a, b) => a - b);
  const placed = fits.length;
  let avg = 0;
  let median = 0;
  let best = 0;
  let worst = 0;
  if (placed > 0) {
    const sum = fits.reduce((acc, value) => acc + value, 0);
    avg = Math.floor(sum / placed);
    median = fits[Math.floor((placed - 1) / 2)];
    best = fits[placed - 1];
    worst = fits[0];
  }
  let pairs = 0;
  let same = 0;
  let near = 0;
  const dirs = [[1, 0], [0, 1]];
  for (const piece of store.pieces.values()) {
    if (piece.pr < 0) {
      continue;
    }
    for (const pair of dirs) {
      const oid = store.occupant(piece.pr + pair[0], piece.pc + pair[1]);
      if (oid === null || oid === piece.pid) {
        continue;
      }
      const other = store.pieces.get(oid);
      if (other === undefined) {
        continue;
      }
      pairs += 1;
      const diff = Math.abs(piece.tone - other.tone);
      if (diff === 0) {
        same += 1;
      } else if (diff <= 5) {
        near += 1;
      }
    }
  }
  return [
    "STATS pieces=" + store.pieces.size + " placed=" + placed + " correct=" + correct +
      " avg=" + avg + " median=" + median + " best=" + best + " worst=" + worst,
    "EDGES pairs=" + pairs + " same=" + same + " near=" + near,
    "ROT " + rotCounts[0] + " " + rotCounts[1] + " " + rotCounts[2] + " " + rotCounts[3],
    "END",
  ];
}

module.exports = { cmdEval, cmdStats };
