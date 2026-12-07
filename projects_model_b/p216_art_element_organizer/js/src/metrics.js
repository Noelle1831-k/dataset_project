"use strict";

const { OUTLIER_BAND } = require("./domain");

function nearestRank(values, percentile) {
  if (values.length === 0) return 0;
  let rank = Math.floor((percentile * values.length + 99) / 100);
  if (rank < 1) rank = 1;
  if (rank > values.length) rank = values.length;
  return values[rank - 1];
}

function computeStats(elements) {
  if (elements.length === 0) {
    return {
      COUNT: 0, TOTAL_WEIGHT: 0, MEAN: 0, MEDIAN: 0, P90: 0, P95: 0,
      MAX: 0, MIN: 0, SPREAD: 0, OUTLIERS: 0,
    };
  }
  const values = elements.map((element) => element.weight)
    .sort((left, right) => left - right);
  let total = 0;
  for (const value of values) total += value;
  const count = values.length;
  const mean = Math.floor(total / count);
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? values[middle]
    : Math.floor((values[middle - 1] + values[middle]) / 2);
  let outliers = 0;
  for (const value of values) {
    if (Math.abs(value - mean) > OUTLIER_BAND) outliers += 1;
  }
  return {
    COUNT: count, TOTAL_WEIGHT: total, MEAN: mean, MEDIAN: median,
    P90: nearestRank(values, 90), P95: nearestRank(values, 95),
    MAX: values[count - 1], MIN: values[0],
    SPREAD: values[count - 1] - values[0], OUTLIERS: outliers,
  };
}

function renderStats(stats) {
  const order = [
    "COUNT", "TOTAL_WEIGHT", "MEAN", "MEDIAN", "P90", "P95", "MAX", "MIN",
    "SPREAD", "OUTLIERS",
  ];
  return order.map((key) => key + " " + String(stats[key]));
}

function renderElements(elements) {
  if (elements.length === 0) return ["EMPTY"];
  return elements.map((element) => (
    element.id + " " + element.kind + " " + element.tag + " "
    + String(element.weight) + " " + element.name
  ));
}

function renderLeaderboard(elements) {
  if (elements.length === 0) return ["EMPTY"];
  return elements.map((element, index) => (
    String(index + 1) + " " + element.id + " " + String(element.weight)
    + " " + element.name
  ));
}

module.exports = {
  nearestRank, computeStats, renderStats, renderElements, renderLeaderboard,
};
