"use strict";

const domain = require("./domain");

// Score algebra, statistical rollups and canonical formatters.
function evaluateScore(layer) {
  const density = domain.strokeDensity(layer);
  const tone = layer.intensity;
  let bonus = Math.floor((layer.filterTotal * 3) / 2);
  if (bonus > domain.BONUS_CAP) {
    bonus = domain.BONUS_CAP;
  }
  return Math.floor((density * 3) / 4) + Math.floor((tone * 2) / 5) + bonus;
}

function evaluateAggregate(values) {
  const count = values.length;
  if (count === 0) {
    return { count: 0, mean: 0, median: 0 };
  }
  const ordered = values.slice().sort((left, right) => left - right);
  let total = 0;
  for (let index = 0; index < ordered.length; index += 1) {
    total += ordered[index];
  }
  const mean = Math.floor(total / count);
  let median = 0;
  if (count % 2 === 1) {
    median = ordered[(count - 1) / 2];
  } else {
    median = Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2);
  }
  return { count, mean, median };
}

function renderLayerLine(layer) {
  const value = evaluateScore(layer);
  return "OK LAYER id=" + layer.id + " cols=" + layer.cols + " rows=" + layer.rows
    + " palette=" + layer.palette + " strokes=" + layer.strokes
    + " intensity=" + layer.intensity + " filters=" + layer.filterCount
    + " score=" + value + " status=" + layer.status;
}

function renderRankLine(position, layer, value) {
  return "RANK " + position + " id=" + layer.id + " score=" + value;
}

function renderRankFooter(stats) {
  return "OK RANK count=" + stats.count + " mean=" + stats.mean + " median=" + stats.median;
}

module.exports = {
  evaluateScore,
  evaluateAggregate,
  renderLayerLine,
  renderRankLine,
  renderRankFooter,
};
