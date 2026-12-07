"use strict";

// Statistical rollups and canonical report formatting.

const { topK, filterRange } = require("./search");

function meanFloor(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianFloor(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  if (ordered.length === 0) {
    return 0;
  }
  const middle = Math.floor((ordered.length - 1) / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle] + ordered[middle + 1]) / 2);
}

function percentileNearest(values, percent) {
  const ordered = values.slice().sort((a, b) => a - b);
  if (ordered.length === 0) {
    return 0;
  }
  const index = Math.floor(((ordered.length - 1) * percent) / 100);
  return ordered[index];
}

function outlierCount(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  if (ordered.length < 4) {
    return 0;
  }
  const q1 = ordered[Math.floor((ordered.length - 1) / 4)];
  const q3 = ordered[Math.floor((3 * (ordered.length - 1)) / 4)];
  const spread = q3 - q1;
  const lowFence = q1 - Math.floor((3 * spread) / 2);
  const highFence = q3 + Math.floor((3 * spread) / 2);
  let total = 0;
  for (const value of ordered) {
    if (value < lowFence || value > highFence) {
      total += 1;
    }
  }
  return total;
}

function summaryLines(reactions, totalRuns) {
  const scores = reactions.map((item) => item.score);
  const yields = reactions.map((item) => item.lastYield);
  return [`SUMMARY count=${reactions.length} runs=${totalRuns} avg_yield=${meanFloor(yields)} avg_score=${meanFloor(scores)}`];
}

function statsLines(reactions) {
  const scores = reactions.map((item) => item.score);
  const min = scores.length > 0 ? Math.min(...scores) : 0;
  const max = scores.length > 0 ? Math.max(...scores) : 0;
  return [`STATS n=${scores.length} min=${min} max=${max} mean=${meanFloor(scores)} median=${medianFloor(scores)} p90=${percentileNearest(scores, 90)} outliers=${outlierCount(scores)}`];
}

function topLines(reactions, k) {
  const entries = topK(reactions, k);
  const lines = [];
  for (const entry of entries) {
    const item = entry.item;
    lines.push(`TOP rank=${entry.position} id=${item.ident} score=${item.score} yield=${item.lastYield} runs=${item.runs}`);
  }
  lines.push(`TOP shown=${entries.length} total=${reactions.length}`);
  return lines;
}

function rangeLines(reactions, low, high) {
  const matches = filterRange(reactions, low, high);
  const lines = [];
  for (let index = 0; index < matches.length; index += 1) {
    const item = matches[index];
    lines.push(`MATCH rank=${index + 1} id=${item.ident} score=${item.score} yield=${item.lastYield}`);
  }
  lines.push(`RANGE matches=${matches.length} total=${reactions.length}`);
  return lines;
}

module.exports = {
  meanFloor, medianFloor, percentileNearest, outlierCount,
  summaryLines, statsLines, topLines, rangeLines,
};
