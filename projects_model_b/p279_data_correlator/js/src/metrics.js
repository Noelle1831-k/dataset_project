"use strict";

const { classifyStrength, coefficientDirection } = require("./domain");
const { makeError } = require("./lexer");

function roundDiv(numerator, denominator) {
  if (denominator === 0) {
    return 0;
  }
  const sign = numerator < 0 ? -1 : 1;
  const magnitude = Math.abs(numerator);
  const base = denominator > 0 ? denominator : -denominator;
  return sign * Math.floor((magnitude + Math.floor(base / 2)) / base);
}

function pearsonBasis(left, right) {
  const count = Math.min(left.length, right.length);
  let sumX = 0;
  let sumY = 0;
  let sumXX = 0;
  let sumYY = 0;
  let sumXY = 0;
  for (let index = 0; index < count; index += 1) {
    const x = left[index];
    const y = right[index];
    sumX += x;
    sumY += y;
    sumXX += x * x;
    sumYY += y * y;
    sumXY += x * y;
  }
  const numerator = count * sumXY - sumX * sumY;
  const denX = count * sumXX - sumX * sumX;
  const denY = count * sumYY - sumY * sumY;
  if (denX <= 0 || denY <= 0) {
    throw makeError("ZERO_VAR", "constant vector");
  }
  const ratio = numerator / Math.sqrt(Number(denX) * Number(denY));
  let magnitude = Math.floor(Math.abs(ratio) * 10000.0 + 0.5);
  if (magnitude > 10000) {
    magnitude = 10000;
  }
  return ratio >= 0 ? magnitude : -magnitude;
}

function midRanks(values) {
  const ordered = values.map((value, index) => [value, index]);
  ordered.sort((left, right) => left[0] - right[0] || left[1] - right[1]);
  const doubled = new Array(values.length).fill(0);
  let cursor = 0;
  while (cursor < ordered.length) {
    let endpoint = cursor;
    while (endpoint + 1 < ordered.length &&
           ordered[endpoint + 1][0] === ordered[cursor][0]) {
      endpoint += 1;
    }
    const size = endpoint - cursor + 1;
    const positionSum = (cursor + 1 + endpoint + 1) * size / 2;
    const midrank = 2 * positionSum / size;
    for (let slot = cursor; slot <= endpoint; slot += 1) {
      doubled[ordered[slot][1]] = midrank;
    }
    cursor = endpoint + 1;
  }
  return doubled;
}

function spearmanBasis(left, right) {
  const count = Math.min(left.length, right.length);
  const leftRank = midRanks(left.slice(0, count));
  const rightRank = midRanks(right.slice(0, count));
  let leftMin = leftRank[0];
  let leftMax = leftRank[0];
  let rightMin = rightRank[0];
  let rightMax = rightRank[0];
  for (let index = 1; index < count; index += 1) {
    leftMin = Math.min(leftMin, leftRank[index]);
    leftMax = Math.max(leftMax, leftRank[index]);
    rightMin = Math.min(rightMin, rightRank[index]);
    rightMax = Math.max(rightMax, rightRank[index]);
  }
  if (leftMin === leftMax || rightMin === rightMax) {
    throw makeError("ZERO_VAR", "constant vector");
  }
  let sumHalf = 0;
  for (let index = 0; index < count; index += 1) {
    const delta = leftRank[index] - rightRank[index];
    sumHalf += delta * delta;
  }
  const denominator = count * (count * count - 1);
  const numerator = 2 * denominator - 3 * sumHalf;
  const basis = roundDiv(numerator * 10000, 2 * denominator);
  return Math.max(-10000, Math.min(10000, basis));
}

function correlateBasis(left, right, method) {
  if (Math.min(left.length, right.length) < 3) {
    throw makeError("SAMPLE", "fewer than three pairs");
  }
  if (method === "spearman") {
    return spearmanBasis(left, right);
  }
  return pearsonBasis(left, right);
}

function percentile(sortedValues, percent) {
  const count = sortedValues.length;
  let position = Math.floor((percent * count + 99) / 100);
  position = Math.max(1, Math.min(count, position));
  return sortedValues[position - 1];
}

function describeSamples(values) {
  const count = values.length;
  if (count === 0) {
    return {
      n: 0, sum: 0, min: 0, max: 0, mean_bp: 0,
      median_bp: 0, p25_bp: 0, p75_bp: 0,
    };
  }
  const ordered = values.slice().sort((left, right) => left - right);
  let total = 0;
  for (const value of ordered) {
    total += value;
  }
  let median;
  if (count % 2 === 1) {
    median = ordered[Math.floor(count / 2)] * 10000;
  } else {
    median = (ordered[count / 2 - 1] + ordered[count / 2]) * 5000;
  }
  return {
    n: count,
    sum: total,
    min: ordered[0],
    max: ordered[count - 1],
    mean_bp: roundDiv(total * 10000, count),
    median_bp: median,
    p25_bp: percentile(ordered, 25) * 10000,
    p75_bp: percentile(ordered, 75) * 10000,
  };
}

function formatCorrelation(left, right, method, coeff) {
  const count = Math.min(left.samples.length, right.samples.length);
  return "OK CORRELATE a=" + left.ident + " b=" + right.ident +
    " method=" + method + " n=" + count + " coeff=" + coeff +
    " strength=" + classifyStrength(coeff) +
    " direction=" + coefficientDirection(coeff);
}

function formatRankHeader(anchor, method, count) {
  return "OK RANK anchor=" + anchor.ident + " method=" + method +
    " count=" + count;
}

function formatRankRow(position, ident, coeff) {
  return String(position) + " id=" + ident + " coeff=" + coeff +
    " strength=" + classifyStrength(coeff);
}

function formatReport(series) {
  const stats = describeSamples(series.samples);
  return "OK REPORT id=" + series.ident + " name=" + series.name +
    " group=" + series.group + " n=" + stats.n + " sum=" + stats.sum +
    " min=" + stats.min + " max=" + stats.max +
    " mean_bp=" + stats.mean_bp + " median_bp=" + stats.median_bp +
    " p25_bp=" + stats.p25_bp + " p75_bp=" + stats.p75_bp;
}

function renderRankings(anchor, method, rows) {
  const lines = [formatRankHeader(anchor, method, rows.length)];
  rows.forEach((row, index) => {
    lines.push(formatRankRow(index + 1, row.ident, row.coeff));
  });
  return lines;
}

module.exports = {
  roundDiv,
  pearsonBasis,
  midRanks,
  spearmanBasis,
  correlateBasis,
  percentile,
  describeSamples,
  formatCorrelation,
  formatRankHeader,
  formatRankRow,
  formatReport,
  renderRankings,
};
