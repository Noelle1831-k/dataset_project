"use strict";

// Predicate filtering and deterministic multi-key leaderboard ordering.
const { boardStatus, boardScore, isComplete } = require("./domain");

function matches(board, criteria) {
  if (criteria.difficulty !== undefined && board.difficulty !== criteria.difficulty) {
    return false;
  }
  if (criteria.status !== undefined && boardStatus(board) !== criteria.status) {
    return false;
  }
  if (criteria.minPieces !== undefined && board.pieces < criteria.minPieces) {
    return false;
  }
  if (criteria.maxPieces !== undefined && board.pieces > criteria.maxPieces) {
    return false;
  }
  return true;
}

function compareBoards(left, right) {
  const scoreDelta = boardScore(right) - boardScore(left);
  if (scoreDelta !== 0) return scoreDelta;
  if (left.elapsed !== right.elapsed) return left.elapsed - right.elapsed;
  if (left.moves !== right.moves) return left.moves - right.moves;
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function filterBoards(registry, criteria) {
  return registry.allBoards().filter((board) => matches(board, criteria));
}

function leaderboard(registry, limit) {
  const completed = registry
    .allBoards()
    .filter((board) => isComplete(board))
    .sort(compareBoards);
  return completed.slice(0, limit);
}

module.exports = { matches, filterBoards, leaderboard };
