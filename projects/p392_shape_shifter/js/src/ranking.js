"use strict";

const { inBoard, pieceCells } = require("./store");

function contribution(game, piece) {
  if (!piece.placed) {
    return { score: 0, hit: 0, off: 0 };
  }
  let hit = 0;
  let off = 0;
  for (const [x, y] of pieceCells(piece)) {
    if (!inBoard(game, x, y)) {
      continue;
    }
    if (game.target[y][x]) {
      hit += 1;
    } else {
      off += 1;
    }
  }
  return { score: hit * 10 - off * 3, hit, off };
}

function rankPieces(game, limit = 5) {
  const entries = [];
  for (const id of Object.keys(game.pieces).map(Number).sort((a, b) => a - b)) {
    const piece = game.pieces[id];
    if (!piece.placed) {
      continue;
    }
    const values = contribution(game, piece);
    entries.push({
      id,
      score: values.score,
      hit: values.hit,
      off: values.off,
    });
  }
  entries.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return left.id - right.id;
  });
  const result = [];
  for (let index = 0; index < entries.length; index += 1) {
    if (index >= limit) {
      break;
    }
    result.push(entries[index]);
  }
  return result;
}

function winner(game) {
  const ranked = rankPieces(game, 1);
  if (ranked.length === 0) {
    return null;
  }
  return ranked[0];
}

module.exports = {
  contribution,
  rankPieces,
  winner,
};
