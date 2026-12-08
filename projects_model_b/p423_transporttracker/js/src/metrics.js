"use strict";

// Statistical rollups and canonical line formatters for reports.

const domain = require("./domain");
const lexer = require("./lexer");

const OUTLIER_BAND_X2 = 1200;
const P90_TENTHS = 9;
const P90_DIVISOR = 10;

function truncDiv(total, count) {
  if (count <= 0) return 0;
  if (total >= 0) return Math.floor(total / count);
  return -Math.floor(-total / count);
}

function average(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return truncDiv(total, values.length);
}

function medianX2(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  const n = ordered.length;
  if (n === 0) return 0;
  if (n % 2 === 1) return ordered[Math.floor(n / 2)] * 2;
  return ordered[n / 2 - 1] + ordered[n / 2];
}

function p90(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  if (ordered.length === 0) return 0;
  const index = Math.floor((P90_TENTHS * (ordered.length - 1)) / P90_DIVISOR);
  return ordered[index];
}

function outliers(values) {
  if (values.length === 0) return 0;
  const midX2 = medianX2(values);
  let count = 0;
  for (const value of values) {
    if (Math.abs(value * 2 - midX2) > OUTLIER_BAND_X2) count += 1;
  }
  return count;
}

function renderReport(repo) {
  const records = repo.records();
  if (records.length === 0) throw new lexer.LexError(lexer.ERR_EMPTY, "registry");
  const delays = records.map((vehicle) => vehicle.delaySec);
  const scores = records.map((vehicle) => domain.scoreOf(vehicle));
  const lines = ["COUNT " + records.length];
  for (const mode of domain.MODES) {
    lines.push("MODE " + mode + " " + repo.modeCount(mode));
  }
  lines.push("TOTAL_PASSENGERS " + repo.totalPassengers());
  lines.push("AVG_DELAY " + average(delays));
  lines.push("MEDIAN_DELAY_X2 " + medianX2(delays));
  lines.push("MAX_DELAY " + Math.max(...delays));
  lines.push("MIN_DELAY " + Math.min(...delays));
  lines.push("AVG_SCORE " + average(scores));
  lines.push("P90_DELAY " + p90(delays));
  lines.push("OUTLIERS " + outliers(delays));
  return lines;
}

module.exports = { truncDiv, average, medianX2, p90, outliers, renderReport };
