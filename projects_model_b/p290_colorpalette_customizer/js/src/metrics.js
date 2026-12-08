"use strict";

const { vibrancy } = require("./domain");

function renderIds(identifiers) {
  // The empty sentinel avoids ambiguous trailing punctuation in line output.
  return identifiers.length === 0 ? "-" : identifiers.join(",");
}

function percentileNearestRank(values, percent) {
  const size = values.length;
  const rank = Math.floor((percent * size + 99) / 100);
  return rank - 1;
}

function rollup(colors) {
  const count = colors.length;
  if (count === 0) {
    return {
      count: 0, meanSat: 0, medianLight: 0,
      p90Vibrancy: 0, meanContrast: 0, hueSpan: 0,
    };
  }
  let satTotal = 0;
  let contrastTotal = 0;
  const lights = [];
  const vibrancies = [];
  const hues = [];
  for (const color of colors) {
    satTotal += color.sat;
    contrastTotal += color.contrast;
    lights.push(color.light);
    vibrancies.push(vibrancy(color));
    hues.push(color.hue);
  }
  lights.sort((left, right) => left - right);
  vibrancies.sort((left, right) => left - right);
  const middle = Math.floor(count / 2);
  const medianLight = count % 2 === 1
    ? lights[middle]
    : Math.floor((lights[middle - 1] + lights[middle]) / 2);
  const p90Vibrancy = vibrancies[percentileNearestRank(vibrancies, 90)];
  return {
    count,
    meanSat: Math.floor(satTotal / count),
    medianLight,
    p90Vibrancy,
    meanContrast: Math.floor(contrastTotal / count),
    hueSpan: Math.max(...hues) - Math.min(...hues),
  };
}

function renderReport(colors) {
  const metrics = rollup(colors);
  return `REPORT count=${metrics.count} mean_sat=${metrics.meanSat} ` +
    `median_light=${metrics.medianLight} p90_vibrancy=${metrics.p90Vibrancy} ` +
    `mean_contrast=${metrics.meanContrast} hue_span=${metrics.hueSpan}`;
}

module.exports = { renderIds, percentileNearestRank, rollup, renderReport };
