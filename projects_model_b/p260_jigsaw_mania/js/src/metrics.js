"use strict";

// Integer metric rollups and canonical output formatters.
const { boardStatus, boardScore, boardProgressBp, isComplete } = require("./domain");

function renderBoard(board) {
  return `BOARD id=${board.id} difficulty=${board.difficulty} pieces=${board.pieces} ` +
    `placed=${board.placed} moves=${board.moves} elapsed=${board.elapsed} ` +
    `hints=${board.hints} status=${boardStatus(board)} score=${boardScore(board)} ` +
    `progress_bp=${boardProgressBp(board)}`;
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function evaluateMetrics(boards) {
  const total = boards.length;
  let complete = 0;
  let progressSum = 0;
  const scores = [];
  for (const board of boards) {
    progressSum += boardProgressBp(board);
    if (isComplete(board)) {
      complete += 1;
      scores.push(boardScore(board));
    }
  }
  const average = total === 0 ? 0 : Math.floor(progressSum / total);
  return {
    total,
    complete,
    avgProgressBp: average,
    medianScore: median(scores),
  };
}

function renderFilter(boards) {
  if (boards.length === 0) return ["EMPTY"];
  const lines = boards.map((board) => renderBoard(board));
  const metrics = evaluateMetrics(boards);
  lines.push(
    `TOTAL count=${metrics.total} complete=${metrics.complete} ` +
    `avg_progress_bp=${metrics.avgProgressBp} median_score=${metrics.medianScore}`
  );
  return lines;
}

function renderLeaderboard(boards) {
  if (boards.length === 0) return ["EMPTY"];
  return boards.map((board, index) =>
    `RANK pos=${index + 1} id=${board.id} score=${boardScore(board)} ` +
    `elapsed=${board.elapsed} moves=${board.moves}`
  );
}

module.exports = {
  renderBoard,
  median,
  evaluateMetrics,
  renderFilter,
  renderLeaderboard,
};
