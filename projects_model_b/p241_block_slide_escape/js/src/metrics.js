"use strict";

const { ESCAPED, metricDistance } = require("./domain");

function statistics(values) {
  const count = values.length;
  if (count === 0) {
    return { mean: 0, median: 0, p90: 0, max: 0, outliers: 0 };
  }
  const ordered = values.slice().sort((left, right) => left - right);
  let total = 0;
  for (const value of ordered) total += value;
  const mean = Math.floor(total / count);
  const median = ordered[Math.floor((count - 1) / 2)];
  let index = Math.floor((9 * count + 9) / 10) - 1;
  if (index >= count) index = count - 1;
  const p90 = ordered[index];
  let outliers = 0;
  for (const value of ordered) {
    if (value * 2 < mean || value > mean * 2) outliers += 1;
  }
  return { mean, median, p90, max: ordered[ordered.length - 1], outliers };
}

function puzzleScore(board, journal) {
  let points = journal.totalPoints();
  if (board.status === ESCAPED) points += 100;
  points -= metricDistance(board) * 2;
  points -= board.undos * 3;
  return points < 0 ? 0 : points;
}

function gradeFor(score) {
  if (score >= 160) return "S";
  if (score >= 110) return "A";
  if (score >= 60) return "B";
  return "C";
}

function renderReport(board, journal, blockCount) {
  const score = puzzleScore(board, journal);
  const stats = statistics(journal.pointValues());
  const line = [
    "REPORT",
    "moves=" + board.moves,
    "pushes=" + board.pushes,
    "undos=" + board.undos,
    "shifts=" + board.shifts,
    "blocks=" + blockCount,
    "distance=" + metricDistance(board),
    "score=" + score,
    "mean=" + stats.mean,
    "median=" + stats.median,
    "p90=" + stats.p90,
    "max=" + stats.max,
    "outliers=" + stats.outliers,
    "status=" + board.status
  ].join(" ");
  return [line, "GRADE " + gradeFor(score)];
}

function renderStateHeader(board, blockCount) {
  return [
    "STATE",
    "w=" + board.width,
    "h=" + board.height,
    "player=" + board.player[0] + "," + board.player[1],
    "exit=" + board.exit[0] + "," + board.exit[1],
    "status=" + board.status,
    "moves=" + board.moves,
    "pushes=" + board.pushes,
    "blocks=" + blockCount,
    "distance=" + metricDistance(board)
  ].join(" ");
}

module.exports = { statistics, puzzleScore, gradeFor, renderReport, renderStateHeader };
