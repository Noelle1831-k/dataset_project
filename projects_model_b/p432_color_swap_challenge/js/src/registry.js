"use strict";

function createRegistry() {
  return {
    board: null,
    movesLeft: 0,
    moveLimit: 0,
    target: 0,
    score: 0,
    cleared: 0,
    maxChain: 0,
    active: false,
    games: 0,
    attempts: 0,
    valid: 0,
    invalid: 0,
    undos: 0,
    hasGame() {
      return this.board !== null;
    },
    start(board, moves, target) {
      this.games += 1;
      this.board = board.clone();
      this.movesLeft = moves;
      this.moveLimit = moves;
      this.target = target;
      this.score = 0;
      this.cleared = 0;
      this.maxChain = 0;
      this.active = true;
    },
    updateActive() {
      this.active = this.hasGame() && this.movesLeft > 0 && this.cleared < this.target;
      return this.active;
    },
    completeSwap(movesUsed) {
      this.movesLeft = Math.max(0, this.movesLeft - movesUsed);
      this.updateActive();
    },
    snapshot() {
      return {
        board: this.board.clone(),
        movesLeft: this.movesLeft,
        score: this.score,
        cleared: this.cleared,
        maxChain: this.maxChain,
        active: this.active,
      };
    },
    restore(snapshot) {
      this.board = snapshot.board.clone();
      this.movesLeft = snapshot.movesLeft;
      this.score = snapshot.score;
      this.cleared = snapshot.cleared;
      this.maxChain = snapshot.maxChain;
      this.updateActive();
    },
    cellCount(color) {
      if (!this.hasGame()) {
        return 0;
      }
      return this.board.cells.filter((value) => value === color).length;
    },
    filledCount() {
      if (!this.hasGame()) {
        return 0;
      }
      return this.board.cells.filter((value) => value !== 0).length;
    },
  };
}

module.exports = { createRegistry };
