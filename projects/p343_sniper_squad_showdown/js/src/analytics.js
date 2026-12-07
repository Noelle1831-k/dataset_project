"use strict";

const ranking = require("./ranking");

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort(function (a, b) {
    return a - b;
  });
  const size = ordered.length;
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function maxOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let best = values[0];
  for (let i = 1; i < values.length; i += 1) {
    if (values[i] > best) {
      best = values[i];
    }
  }
  return best;
}

function collapse(state) {
  let kills = 0;
  let misses = 0;
  let totalScore = 0;
  for (let i = 0; i < state.snipers.length; i += 1) {
    const s = state.snipers[i];
    kills += s.kills;
    misses += s.misses;
    totalScore += s.score;
  }
  const shots = kills + misses;
  let accuracy = 0;
  if (shots > 0) {
    accuracy = Math.floor(kills * 10000 / shots);
  }
  const values = [];
  for (let i = 0; i < state.targets.length; i += 1) {
    if (state.targets[i].state === "ELIMINATED") {
      values.push(state.targets[i].value);
    }
  }
  let valueSum = 0;
  for (let i = 0; i < values.length; i += 1) {
    valueSum += values[i];
  }
  let mean = 0;
  if (values.length > 0) {
    mean = Math.floor(valueSum / values.length);
  }
  return {
    shots: shots,
    kills: kills,
    misses: misses,
    accuracy: accuracy,
    score: totalScore,
    value: valueSum,
    mean: mean,
    median: medianOf(values),
    best: maxOf(values),
  };
}

function queryStats(state) {
  const agg = collapse(state);
  const top = ranking.leader(state);
  return [
    "STATS shots " + agg.shots + " kills " + agg.kills + " misses " + agg.misses +
      " accuracy " + agg.accuracy,
    "STATS score " + agg.score + " value " + agg.value,
    "STATS mean " + agg.mean + " median " + agg.median + " best " + agg.best,
    "STATS alert " + state.alert + " status " + state.status + " top " + top,
  ];
}

module.exports = { medianOf, maxOf, collapse, queryStats };
