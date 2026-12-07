"use strict";

function correctIds(board) {
  const ids = [];
  for (let i = 0; i < board.pieces.length; i += 1) {
    if (board.pieces[i].isCorrect()) {
      ids.push(board.pieces[i].pid);
    }
  }
  return ids;
}

function rankDesc(ids, limit) {
  const ordered = ids.slice().sort((a, b) => b - a);
  if (limit <= 0) {
    return [];
  }
  if (ordered.length <= limit) {
    return ordered;
  }
  return ordered.slice(0, limit);
}

function bestId(board) {
  const candidates = correctIds(board);
  let best = 0;
  for (let i = 0; i < candidates.length; i += 1) {
    if (candidates[i] > best) {
      best = candidates[i];
    }
  }
  return best;
}

function rankKey(piece, homeIndex) {
  const correctRank = piece.isCorrect() ? 0 : 1;
  let distance = 0;
  if (piece.placed < 0) {
    distance = 1 << 20;
  } else {
    distance = Math.abs(piece.placed - homeIndex);
  }
  return [correctRank, distance, piece.pid];
}

function compareKeys(left, right) {
  for (let i = 0; i < left.length; i += 1) {
    if (left[i] !== right[i]) {
      return left[i] < right[i] ? -1 : 1;
    }
  }
  return 0;
}

function orderedPieces(board) {
  const scored = [];
  for (let i = 0; i < board.pieces.length; i += 1) {
    const piece = board.pieces[i];
    const home = piece.homeR * board.cols + piece.homeC;
    scored.push({ key: rankKey(piece, home), pid: piece.pid });
  }
  scored.sort((a, b) => compareKeys(a.key, b.key));
  return scored.map((entry) => entry.pid);
}

function topKByRotation(board, limit) {
  const candidates = [];
  for (let i = 0; i < board.pieces.length; i += 1) {
    const piece = board.pieces[i];
    if (piece.placed < 0) {
      continue;
    }
    candidates.push([piece.rot, piece.pid]);
  }
  candidates.sort((a, b) => (a[0] === b[0] ? a[1] - b[1] : a[0] - b[0]));
  const kept = [];
  for (let i = 0; i < candidates.length; i += 1) {
    if (kept.length >= limit) {
      break;
    }
    kept.push(candidates[i][1]);
  }
  return kept;
}

module.exports = {
  correctIds,
  rankDesc,
  bestId,
  rankKey,
  compareKeys,
  orderedPieces,
  topKByRotation,
};
