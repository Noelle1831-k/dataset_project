"use strict";

const domain = require("./domain");

function orderedScores(values) {
  return values.map((value) => Number(value)).sort((a, b) => a - b);
}

function mean(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = orderedScores(values);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  if (values.length === 0) return 0;
  const ordered = orderedScores(values);
  let rank = Math.floor((percent * ordered.length + 99) / 100);
  rank = Math.max(1, Math.min(ordered.length, rank));
  return ordered[rank - 1];
}

function maximum(values) {
  return values.length ? Math.max(...values) : 0;
}

function minimum(values) {
  return values.length ? Math.min(...values) : 0;
}

function summaryLine(scores) {
  return `mean=${mean(scores)} median=${median(scores)} p90=${percentile(scores, 90)} ` +
         `min=${minimum(scores)} max=${maximum(scores)}`;
}

function rankLine(rank, character) {
  return `RANK rank=${rank} id=${character.id} score=${domain.score(character)} ` +
         `level=${character.level} name=${character.name}`;
}

function scoreValue(character) {
  return domain.score(character);
}

module.exports = {
  orderedScores, mean, median, percentile, maximum, minimum,
  summaryLine, rankLine, scoreValue,
};
