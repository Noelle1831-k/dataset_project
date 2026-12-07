"use strict";

const { DomainError, orderedRecords } = require("./domain");

function evaluateMetrics(records) {
  const ordered = orderedRecords(records);
  if (ordered.length === 0) {
    throw new DomainError("EMPTY");
  }
  const scores = ordered.map((record) => record.score);
  const sorted = scores.slice().sort((left, right) => left - right);
  const count = scores.length;
  let total = 0;
  for (const score of scores) {
    total += score;
  }
  const mean = Math.floor(total / count);
  let median = sorted[Math.floor(count / 2)];
  if (count % 2 === 0) {
    median = Math.floor((sorted[count / 2 - 1] + sorted[count / 2]) / 2);
  }
  const best = sorted[count - 1];
  const worst = sorted[0];
  const spread = best - worst;
  const consistency = 10000 - spread * 10;
  let minutes = 0;
  for (const record of ordered) {
    minutes += record.minutes;
  }
  const delta = ordered[count - 1].score - ordered[0].score;
  let outliers = 0;
  for (const score of scores) {
    if (score * 5 < mean * 4) {
      outliers += 1;
    }
  }
  return {
    games: count,
    total,
    mean,
    median,
    best,
    worst,
    spread,
    consistency,
    minutes,
    delta,
    outliers,
  };
}

function formatReport(athlete, stats) {
  return `REPORT athlete=${athlete.athleteId} sport=${athlete.sport} games=${stats.games} `
    + `total=${stats.total} mean=${stats.mean} median=${stats.median} best=${stats.best} `
    + `worst=${stats.worst} spread=${stats.spread} consistency=${stats.consistency} `
    + `minutes=${stats.minutes} delta=${stats.delta} outliers=${stats.outliers}`;
}

function formatRank(sport, total, rows) {
  const lines = [`RANK sport=${sport} count=${total}`];
  for (let index = 0; index < rows.length; index += 1) {
    const row = rows[index];
    lines.push(
      `RANK pos=${index + 1} athlete=${row.athlete} best=${row.best} `
      + `total=${row.total} games=${row.games}`,
    );
  }
  return lines;
}

module.exports = { evaluateMetrics, formatReport, formatRank };
