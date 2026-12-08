"use strict";

const { OUTLIER_DELTA } = require("./domain");
const { expectArity, decodeGame } = require("./lexer");

// Integer statistics and the canonical REPORT renderer.

function truncDiv(value, divisor) {
  const sign = value < 0 ? -1 : 1;
  return sign * Math.floor(Math.abs(value) / divisor);
}

function meanBp(total, count) {
  if (count <= 0) {
    return 0;
  }
  return truncDiv(total * 10000, count);
}

function medianValue(values, count) {
  if (count % 2 === 1) {
    return values[Math.floor(count / 2)];
  }
  const left = values[count / 2 - 1];
  const right = values[count / 2];
  return truncDiv(left + right, 2);
}

function percentileNearest(values, count, percent) {
  let rank = Math.floor((count * percent + 99) / 100);
  if (rank < 1) {
    rank = 1;
  }
  if (rank > count) {
    rank = count;
  }
  return values[rank - 1];
}

function countOutliers(values, center) {
  let total = 0;
  for (const value of values) {
    let distance = value - center;
    if (distance < 0) {
      distance = -distance;
    }
    if (distance >= OUTLIER_DELTA) {
      total += 1;
    }
  }
  return total;
}

function evaluateReport(registry, tokens) {
  expectArity(tokens, 2, 2);
  const game = decodeGame(tokens[1]);
  const rows = registry.gamePlayers(game);
  if (rows.length === 0) {
    return [`OK REPORT game=${game} count=0`];
  }
  const values = rows.map((player) => player.score).sort((a, b) => a - b);
  const count = values.length;
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const center = medianValue(values, count);
  const line = `OK REPORT game=${game} count=${count} total=${total} ` +
    `min=${values[0]} max=${values[count - 1]} mean_bp=${meanBp(total, count)} ` +
    `median_bp=${center * 10000} p90=${percentileNearest(values, count, 90)} ` +
    `outliers=${countOutliers(values, center)}`;
  return [line];
}

module.exports = {
  truncDiv,
  meanBp,
  medianValue,
  percentileNearest,
  countOutliers,
  evaluateReport,
};
