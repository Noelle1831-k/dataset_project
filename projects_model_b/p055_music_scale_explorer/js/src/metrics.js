"use strict";

const { topScale } = require("./search");

function averageBasisPoints(total, count) {
  if (count === 0) {
    return 0;
  }
  return Math.floor((total * 10000) / count);
}

function percentile(sortedValues, percent) {
  if (sortedValues.length === 0) {
    return 0;
  }
  const index = Math.floor(((sortedValues.length - 1) * percent) / 100);
  return sortedValues[index];
}

function evaluateMetrics(scales) {
  if (scales.length === 0) {
    return {
      count: 0,
      totalRating: 0,
      avgBp: 0,
      median: 0,
      p90: 0,
      top: "-",
      uniqueMin: 0,
      uniqueMax: 0,
    };
  }
  const ratings = scales.map((scale) => scale.rating).sort((a, b) => a - b);
  const uniques = scales.map((scale) => scale.uniqueCount());
  const leader = topScale(scales);
  let total = 0;
  for (const rating of ratings) {
    total += rating;
  }
  const count = scales.length;
  return {
    count,
    totalRating: total,
    avgBp: averageBasisPoints(total, count),
    median: ratings[Math.floor(count / 2)],
    p90: percentile(ratings, 90),
    top: leader.scaleId,
    uniqueMin: Math.min(...uniques),
    uniqueMax: Math.max(...uniques),
  };
}

function renderReport(values) {
  return (
    `OK REPORT count=${values.count} total_rating=${values.totalRating} ` +
    `avg_bp=${values.avgBp} median=${values.median} p90=${values.p90} ` +
    `top=${values.top} unique_min=${values.uniqueMin} ` +
    `unique_max=${values.uniqueMax}`
  );
}

function renderFilterRow(scale) {
  return (
    `ITEM id=${scale.scaleId} name=${scale.name} root=${scale.root} ` +
    `rating=${scale.rating} degrees=${scale.degrees()} span=${scale.span()}`
  );
}

function renderScale(scale) {
  return (
    `OK SCALE id=${scale.scaleId} name=${scale.name} root=${scale.root} ` +
    `rating=${scale.rating} degrees=${scale.degrees()} span=${scale.span()} ` +
    `unique=${scale.uniqueCount()} pattern=${scale.patternText()} ` +
    `pitches=${scale.pitchesText()}`
  );
}

module.exports = {
  averageBasisPoints,
  percentile,
  evaluateMetrics,
  renderReport,
  renderFilterRow,
  renderScale,
};
