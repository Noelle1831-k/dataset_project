"use strict";

const search = require("./search");

function accuracyBps(samples, model) {
  if (samples.length === 0) {
    return 0;
  }
  let correct = 0;
  for (const item of samples) {
    const predicted = search.nearestCentroid(model, item.x, item.y).label;
    if (predicted === item.label) {
      correct += 1;
    }
  }
  return Math.floor((correct * 10000) / samples.length);
}

function formatError(code) {
  return ["ERR " + String(code)];
}

function formatResult(result) {
  if (!result.ok) {
    return formatError(result.error || "INTERNAL");
  }
  if (result.kind === "REGISTER") {
    return [`REGISTER id=${result.id} class=${result.label} total=${result.total}`];
  }
  if (result.kind === "UPDATE") {
    return [`UPDATE id=${result.id} class=${result.label} total=${result.total}`];
  }
  if (result.kind === "REMOVE") {
    return [`REMOVE id=${result.id} total=${result.total}`];
  }
  if (result.kind === "TRAIN") {
    return [
      `TRAIN classes=${result.classes} samples=${result.samples} ` +
      `accuracy_bps=${result.accuracy_bps}`,
    ];
  }
  if (result.kind === "PREDICT") {
    return [
      `PREDICT class=${result.label} distance=${result.distance} ` +
      `centroids=${result.centroids}`,
    ];
  }
  if (result.kind === "ROLLBACK") {
    const trained = result.trained ? 1 : 0;
    return [
      `ROLLBACK restored=${result.restored} total=${result.total} trained=${trained}`,
    ];
  }
  if (result.kind === "LEADERBOARD") {
    const lines = [];
    result.rows.forEach((row, index) => {
      lines.push(
        `LEADERBOARD rank=${index + 1} class=${row.label} count=${row.count} ` +
        `centroid=${row.cx},${row.cy} spread=${row.spread}`
      );
    });
    return lines;
  }
  return formatError("INTERNAL");
}

module.exports = { accuracyBps, formatError, formatResult };
