"use strict";

const { EMPTY_ID } = require("./store");

function summarize(board) {
  const placed = board.placedCount();
  const correct = board.correctCount();
  const empty = board.total - placed;
  const rot = board.rotationSum();
  return { placed, correct, empty, rot };
}

function efficiencyPermille(correct, placed) {
  let denominator = placed;
  if (denominator < 1) {
    denominator = 1;
  }
  return Math.floor((10000 * correct) / denominator);
}

function averageRotation(rotTotal, placed) {
  if (placed <= 0) {
    return 0;
  }
  return Math.floor(rotTotal / placed);
}

function medianRotation(board) {
  const values = [];
  for (let i = 0; i < board.pieces.length; i += 1) {
    if (board.pieces[i].placed >= 0) {
      values.push(board.pieces[i].rot);
    }
  }
  if (values.length === 0) {
    return 0;
  }
  values.sort((a, b) => a - b);
  const n = values.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return values[mid];
  }
  return Math.floor((values[mid - 1] + values[mid]) / 2);
}

function outlierCount(board, threshold) {
  let count = 0;
  for (let i = 0; i < board.pieces.length; i += 1) {
    const piece = board.pieces[i];
    if (piece.placed < 0) {
      continue;
    }
    if (piece.rot > threshold) {
      count += 1;
    }
  }
  return count;
}

function formatStats(board, rankingMod) {
  const stats = summarize(board);
  const best = rankingMod.bestId(board);
  const top = rankingMod.rankDesc(rankingMod.correctIds(board), 5);
  const eff = efficiencyPermille(stats.correct, stats.placed);
  const lines = [];
  lines.push(
    `STATS placed=${stats.placed} correct=${stats.correct} empty=${stats.empty} rot=${stats.rot} best=${best}`
  );
  lines.push(`EFF ${eff}`);
  if (top.length > 0) {
    lines.push("RANK " + top.join(" "));
  } else {
    lines.push("RANK -");
  }
  return lines;
}

function renderBoard(board) {
  const lines = [];
  lines.push(`BOARD ${board.rows} ${board.cols}`);
  let row = 0;
  while (row < board.rows) {
    const tokens = [];
    let col = 0;
    while (col < board.cols) {
      const owner = board.slots[row * board.cols + col];
      tokens.push(owner === EMPTY_ID ? "." : String(owner));
      col += 1;
    }
    lines.push(tokens.join(" "));
    row += 1;
  }
  const placed = board.placedCount();
  const correct = board.correctCount();
  lines.push(`PLACED ${placed} correct ${correct}`);
  return lines;
}

module.exports = {
  summarize,
  efficiencyPermille,
  averageRotation,
  medianRotation,
  outlierCount,
  formatStats,
  renderBoard,
};
