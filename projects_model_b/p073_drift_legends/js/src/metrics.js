"use strict";

function summarize(runs) {
  const scores = runs.map((run) => run.score).sort((left, right) => left - right);
  const count = scores.length;
  let total = 0;
  for (const score of scores) {
    total += score;
  }
  if (count === 0) {
    return { count: 0, total: 0, mean: 0, median: 0, best: 0, spread: 0, legends: 0 };
  }
  const middle = Math.floor(count / 2);
  const median = count % 2 === 0
    ? Math.floor((scores[middle - 1] + scores[middle]) / 2)
    : scores[middle];
  let legends = 0;
  for (const run of runs) {
    if (run.grade === "LEGEND") {
      legends += 1;
    }
  }
  return {
    count,
    total,
    mean: Math.floor(total / count),
    median,
    best: scores[count - 1],
    spread: scores[count - 1] - scores[0],
    legends,
  };
}

function renderReport(stats) {
  return "OK REPORT count=" + stats.count + " total=" + stats.total +
    " mean=" + stats.mean + " median=" + stats.median + " best=" + stats.best +
    " spread=" + stats.spread + " legends=" + stats.legends;
}

function renderFilter(rows) {
  const lines = ["OK FILTER count=" + rows.length];
  for (const run of rows) {
    lines.push(`ROW driver=${run.driver} car=${run.car} score=${run.score} class=${run.grade}`);
  }
  return lines;
}

function renderBoard(rows) {
  const lines = ["OK LEADERBOARD count=" + rows.length];
  for (let index = 0; index < rows.length; index += 1) {
    const run = rows[index];
    lines.push(`RANK pos=${index + 1} driver=${run.driver} score=${run.score}`);
  }
  return lines;
}

module.exports = { summarize, renderReport, renderFilter, renderBoard };
