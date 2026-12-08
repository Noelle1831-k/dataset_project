"use strict";
/** Exact integer statistics and canonical report rendering. */
const { DENSE, QUALITIES, STABLE, isDense, loopScore, qualityCounts } = require("./domain");

function formatTenths(value) {
  return `${Math.floor(value / 10)}.${value % 10}`;
}

function evaluateMetrics(loop) {
  const beats = Object.values(loop.chords).map((chord) => chord.beats).sort((a, b) => a - b);
  const count = beats.length;
  let total = 0;
  for (const beat of beats) {
    total += beat;
  }
  const meanX10 = Math.floor(total * 10 / count);
  const middle = Math.floor(count / 2);
  const medianX10 = count % 2 === 1
    ? beats[middle] * 10
    : (beats[middle - 1] + beats[middle]) * 5;
  const rank = Math.floor((9 * count + 9) / 10);
  const p90X10 = beats[rank - 1] * 10;
  return {
    count,
    total,
    meanX10,
    medianX10,
    p90X10,
    score: loopScore(loop),
    status: isDense(loop) ? DENSE : STABLE,
    qualities: qualityCounts(loop),
  };
}

function renderReport(loop) {
  const stats = evaluateMetrics(loop);
  const histogram = QUALITIES.map((quality) => `${quality}:${stats.qualities[quality]}`).join(",");
  return `REPORT id=${loop.id} tempo=${loop.tempo} key=${loop.key} chords=${stats.count} `
    + `beats=${stats.total} mean=${formatTenths(stats.meanX10)} `
    + `median=${formatTenths(stats.medianX10)} p90=${formatTenths(stats.p90X10)} `
    + `score=${stats.score} status=${stats.status} qualities=${histogram}`;
}

module.exports = { evaluateMetrics, formatTenths, renderReport };
