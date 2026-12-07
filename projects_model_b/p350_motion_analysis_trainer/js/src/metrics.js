"use strict";

const { flagsFor, flagsText, gradeFor } = require("./domain");

function techniqueScore(athlete) {
  // Integer basis points only: no floating point rounding ties anywhere.
  if (athlete.samples.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < athlete.samples.length; i += 1) {
    total += athlete.samples[i].accuracy;
  }
  return Math.floor(total / athlete.samples.length);
}

function angleValues(athlete) {
  const values = athlete.samples.map((sample) => sample.angle);
  values.sort((left, right) => left - right);
  return values;
}

function meanAngle(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < values.length; i += 1) {
    total += values[i];
  }
  return Math.floor(total / values.length);
}

function medianAngle(values) {
  if (values.length === 0) {
    return 0;
  }
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function percentile(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const index = Math.floor(((values.length - 1) * percent) / 100);
  return values[index];
}

function spreadOf(values) {
  if (values.length === 0) {
    return 0;
  }
  return values[values.length - 1] - values[0];
}

function evaluateMetrics(athlete) {
  const values = angleValues(athlete);
  const score = techniqueScore(athlete);
  return {
    samples: athlete.samples.length,
    score,
    grade: gradeFor(score),
    flags: flagsText(flagsFor(athlete)),
    mean: meanAngle(values),
    median: medianAngle(values),
    p90: percentile(values, 90),
    min: values.length > 0 ? values[0] : 0,
    max: values.length > 0 ? values[values.length - 1] : 0,
    spread: spreadOf(values),
  };
}

function renderEval(aid, stats) {
  return `OK EVAL id=${aid} samples=${stats.samples} score=${stats.score} grade=${stats.grade} flags=${stats.flags}`;
}

function renderReport(aid, stats) {
  return `OK REPORT id=${aid} samples=${stats.samples} mean=${stats.mean} median=${stats.median} ` +
    `p90=${stats.p90} min=${stats.min} max=${stats.max} spread=${stats.spread} ` +
    `score=${stats.score} grade=${stats.grade} flags=${stats.flags}`;
}

function renderRow(aid, stats) {
  return `ROW id=${aid} score=${stats.score} grade=${stats.grade}`;
}

function renderRank(position, aid, score) {
  return `RANK ${position} id=${aid} score=${score}`;
}

module.exports = {
  techniqueScore, angleValues, meanAngle, medianAngle, percentile, spreadOf,
  evaluateMetrics, renderEval, renderReport, renderRow, renderRank,
};
