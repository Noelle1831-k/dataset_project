"use strict";

function createJournal(limit = 80) {
  const stack = [];

  function reset() {
    stack.length = 0;
  }

  function capture(run) {
    const board = run.board.map((row) => row.slice());
    stack.push({
      runId: run.id, board, score: run.score, lines: run.lines,
      moves: run.moves, combo: run.combo, status: run.status,
      hand: run.hand.slice(), nextIndex: run.nextIndex,
      moveScores: run.moveScores.slice(),
    });
    if (stack.length > limit) stack.shift();
  }

  function rollback(run, count) {
    let applied = 0;
    while (applied < count && stack.length > 0) {
      const snap = stack.pop();
      if (snap.runId !== run.id) continue;
      run.board = snap.board.map((row) => row.slice());
      run.score = snap.score;
      run.lines = snap.lines;
      run.moves = snap.moves;
      run.combo = snap.combo;
      run.status = snap.status;
      run.hand = snap.hand.slice();
      run.nextIndex = snap.nextIndex;
      run.moveScores = snap.moveScores.slice();
      applied += 1;
    }
    return applied;
  }

  function depth() {
    return stack.length;
  }

  return { reset, capture, rollback, depth };
}

module.exports = { createJournal };
