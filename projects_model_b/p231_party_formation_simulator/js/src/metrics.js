"use strict";

const { clampScore } = require("./domain");

function computeMedian(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function scoreComponents(heroes) {
  const count = heroes.length;
  let powerTotal = 0;
  let synergyTotal = 0;
  for (const hero of heroes) {
    powerTotal += hero.power;
    synergyTotal += hero.synergy;
  }
  const avgPower = Math.floor(powerTotal / count);
  const avgSynergy = Math.floor(synergyTotal / count);
  const coverage = new Set(heroes.map((hero) => hero.role)).size;
  const rawScore = Math.floor(avgPower * 6 / 10)
    + Math.floor(avgSynergy * 2 / 10)
    + coverage * 300
    + count * 100;
  return {
    score: clampScore(rawScore),
    avgPower,
    avgSynergy,
    coverage,
    median: computeMedian(heroes.map((hero) => hero.power)),
  };
}

function renderRank(ranked) {
  const lines = ranked.map((row) =>
    `RANK rank=${row.rank} party=${row.partyId} score=${row.score}`);
  lines.push(`RANK END count=${ranked.length}`);
  return lines;
}

module.exports = { computeMedian, scoreComponents, renderRank };
