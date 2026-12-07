"use strict";

const { CELLS, countConflicts, filledCount } = require("./store");
const { candidateTotal } = require("./query");

function computeScore(board) {
  const givens = board.givensCount;
  const filled = filledCount(board);
  let score = (CELLS - givens) * 3;
  score += (filled - givens) * 7;
  score += board.hints * 4;
  score -= board.invalid * 2;
  score -= board.undos;
  return score;
}

function statsLine(board) {
  const givens = board.givensCount;
  const filled = filledCount(board);
  const empties = CELLS - filled;
  const conflicts = countConflicts(board.cells);
  const candidates = candidateTotal(board);
  const score = computeScore(board);
  return (
    `STATS givens=${givens} filled=${filled} empties=${empties} moves=${board.moves} ` +
    `invalid=${board.invalid} hints=${board.hints} undos=${board.undos} ` +
    `conflicts=${conflicts} candidates=${candidates} score=${score}`
  );
}

module.exports = {
  computeScore,
  statsLine,
};
