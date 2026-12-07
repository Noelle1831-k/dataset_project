"use strict";

function makeSnapshot(game) {
  const boardCopy = [];
  for (let r = 0; r < game.board.length; r += 1) {
    boardCopy.push(game.board[r].slice());
  }
  return {
    board: boardCopy,
    score: game.score,
    moves: game.moves,
    totalCleared: game.totalCleared,
    maxCombo: game.maxCombo,
    status: game.status,
    validSwaps: game.validSwaps,
    invalidSwaps: game.invalidSwaps,
    colorCounts: game.colorCounts.slice(),
    fillId: game.fillId,
    cascadeLen: game.cascades.length
  };
}

function pushSnapshot(game) {
  game.snapshots.push(makeSnapshot(game));
}

function discardLast(game) {
  if (game.snapshots.length > 0) {
    game.snapshots.pop();
  }
}

function restoreSnapshot(game, snap) {
  game.board = [];
  for (let r = 0; r < snap.board.length; r += 1) {
    game.board.push(snap.board[r].slice());
  }
  game.score = snap.score;
  game.moves = snap.moves;
  game.totalCleared = snap.totalCleared;
  game.maxCombo = snap.maxCombo;
  game.status = snap.status;
  game.validSwaps = snap.validSwaps;
  game.invalidSwaps = snap.invalidSwaps;
  game.colorCounts = snap.colorCounts.slice();
  game.fillId = snap.fillId;
  game.cascades = game.cascades.slice(0, snap.cascadeLen);
}

function undo(game) {
  if (game.snapshots.length === 0) {
    return false;
  }
  const snap = game.snapshots.pop();
  restoreSnapshot(game, snap);
  return true;
}

function recordCascade(game, moveNo, combo, cleared, gain) {
  game.cascades.push({
    move: moveNo,
    combo,
    cleared,
    gain
  });
}

module.exports = {
  makeSnapshot,
  pushSnapshot,
  discardLast,
  restoreSnapshot,
  undo,
  recordCascade
};
