"use strict";

const { occupiedMap, pieceCells, inBoard, sortedPieces } = require("./store");

function filteredPieces(game, kind, placed) {
  const result = [];
  for (const piece of sortedPieces(game)) {
    if (kind !== undefined && piece.kind !== kind) {
      continue;
    }
    if (placed !== undefined && piece.placed !== placed) {
      continue;
    }
    result.push(piece);
  }
  return result;
}

function pieceHits(game, piece) {
  if (!piece.placed) {
    return 0;
  }
  let hit = 0;
  for (const [x, y] of pieceCells(piece)) {
    if (inBoard(game, x, y) && game.target[y][x]) {
      hit += 1;
    }
  }
  return hit;
}

function targetTotal(game) {
  let total = 0;
  for (let y = 0; y < game.height; y += 1) {
    for (let x = 0; x < game.width; x += 1) {
      if (game.target[y][x]) {
        total += 1;
      }
    }
  }
  return total;
}

function coverageCounts(game) {
  const marks = occupiedMap(game);
  let covered = 0;
  let offTarget = 0;
  for (const key of marks.keys()) {
    const index = Number(key);
    const y = Math.floor(index / game.width);
    const x = index % game.width;
    if (game.target[y][x]) {
      covered += 1;
    } else {
      offTarget += 1;
    }
  }
  let placed = 0;
  for (const piece of Object.values(game.pieces)) {
    if (piece.placed) {
      placed += 1;
    }
  }
  return {
    target: targetTotal(game),
    covered,
    off: offTarget,
    placed,
    area: marks.size,
  };
}

function boardRows(game) {
  const marks = occupiedMap(game);
  const rows = [];
  for (let y = 0; y < game.height; y += 1) {
    let row = "";
    for (let x = 0; x < game.width; x += 1) {
      const marked = marks.has(y * game.width + x);
      const target = game.target[y][x];
      if (marked && target) {
        row += "X";
      } else if (marked) {
        row += "o";
      } else if (target) {
        row += ".";
      } else {
        row += "-";
      }
    }
    rows.push(row);
  }
  return rows;
}

function formatPiece(game, piece) {
  const hit = piece.placed ? pieceHits(game, piece) : 0;
  const state = piece.placed ? "p=1" : "p=0";
  return "P " + piece.id + " " + piece.kind + " " + piece.size +
    " rot=" + piece.rot + " x=" + piece.x + " y=" + piece.y +
    " " + state + " hit=" + hit;
}

function stateLines(game) {
  const counts = coverageCounts(game);
  const lines = ["STATE w=" + game.width + " h=" + game.height +
    " placed=" + counts.placed + " target=" + counts.target +
    " covered=" + counts.covered + " off=" + counts.off +
    " area=" + counts.area];
  for (const row of boardRows(game)) {
    lines.push("ROW " + row);
  }
  lines.push("PIECES");
  for (const piece of sortedPieces(game)) {
    lines.push(formatPiece(game, piece));
  }
  lines.push("END");
  return lines;
}

module.exports = {
  filteredPieces,
  pieceHits,
  targetTotal,
  coverageCounts,
  boardRows,
  formatPiece,
  stateLines,
};
