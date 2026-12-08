"use strict";

const { boardState } = require("./domain");

function evaluate(records, pieceCount, slots) {
  const counts = { EXACT: 0, PARTIAL: 0, MISMATCH: 0, OFF: 0 };
  const points = [];
  for (const record of records) {
    counts[record.label] += 1;
    points.push(record.points);
  }
  let total = 0;
  for (const value of points) total += value;
  let fitBp = Math.floor(total * 10000 / Math.max(1, slots * 100));
  if (fitBp > 10000) fitBp = 10000;
  const mean = points.length === 0 ? 0 : Math.floor(total / points.length);
  const ordered = points.slice().sort((a, b) => a - b);
  let median = 0;
  let p90 = 0;
  if (ordered.length > 0) {
    median = ordered[Math.floor((ordered.length - 1) / 2)];
    const index = Math.floor((9 * ordered.length + 9) / 10) - 1;
    p90 = ordered[Math.min(index, ordered.length - 1)];
  }
  const threshold = Math.floor(mean / 2);
  let outliers = 0;
  for (const value of points) {
    if (value < threshold) outliers += 1;
  }
  return {
    state: boardState(pieceCount, counts.EXACT, slots),
    exact: counts.EXACT,
    partial: counts.PARTIAL,
    mismatch: counts.MISMATCH,
    off: counts.OFF,
    slots,
    pieces: pieceCount,
    score: total,
    fit_bp: fitBp,
    mean,
    median,
    p90,
    outliers,
  };
}

function renderScore(summary, alert) {
  return "SCORE state=" + summary.state
    + " exact=" + summary.exact
    + " partial=" + summary.partial
    + " mismatch=" + summary.mismatch
    + " off=" + summary.off
    + " slots=" + summary.slots
    + " pieces=" + summary.pieces
    + " score=" + summary.score
    + " fit_bp=" + summary.fit_bp
    + " mean=" + summary.mean
    + " median=" + summary.median
    + " p90=" + summary.p90
    + " outliers=" + summary.outliers
    + " alert=" + alert;
}

function renderList(records, total) {
  const lines = ["LIST count=" + total];
  for (const record of records) {
    const piece = record.piece;
    lines.push("PIECE id=" + piece.id + " shape=" + piece.shape
      + " x=" + piece.x + " y=" + piece.y + " rot=" + piece.rot
      + " fit=" + record.points + " class=" + record.label);
  }
  return lines;
}

module.exports = { evaluate, renderScore, renderList };
