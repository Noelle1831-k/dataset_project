"use strict";

const { resolveScore, resolveStatus } = require("./domain");

function meanInteger(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (let index = 0; index < values.length; index += 1) {
    total += values[index];
  }
  return Math.floor(total / values.length);
}

function medianInteger(values) {
  if (values.length === 0) return 0;
  const ordered = [...values].sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function nearestRank(values, percent) {
  if (values.length === 0) return 0;
  const ordered = [...values].sort((left, right) => left - right);
  const rank = Math.floor((percent * ordered.length + 99) / 100);
  const index = Math.min(Math.max(rank - 1, 0), ordered.length - 1);
  return ordered[index];
}

function findOutlier(registry) {
  const planets = registry.sortedPlanets();
  if (planets.length === 0) return { pid: null, deviation: 0 };
  const scores = planets.map((planet) => resolveScore(planet));
  const meanScore = meanInteger(scores);
  let choice = null;
  for (const planet of planets) {
    const deviation = Math.abs(resolveScore(planet) - meanScore);
    if (choice === null || deviation > choice.deviation
      || (deviation === choice.deviation && planet.pid < choice.pid)) {
      choice = { pid: planet.pid, deviation };
    }
  }
  return choice;
}

function renderReport(registry) {
  const planets = registry.sortedPlanets();
  const resources = planets.map((planet) => planet.resource);
  const scores = planets.map((planet) => resolveScore(planet));
  const hazard = planets.filter((planet) =>
    resolveStatus(planet) === "HAZARD").length;
  const first = "REPORT planets=" + planets.length
    + " resource_mean=" + meanInteger(resources)
    + " resource_median=" + medianInteger(resources)
    + " score_p90=" + nearestRank(scores, 90)
    + " score_min=" + (scores.length ? Math.min(...scores) : 0)
    + " score_max=" + (scores.length ? Math.max(...scores) : 0)
    + " hazard=" + hazard;
  const counts = registry.statusCounts();
  const second = "STATUS thriving=" + counts.THRIVING
    + " stable=" + counts.STABLE + " fragile=" + counts.FRAGILE
    + " hazard=" + counts.HAZARD;
  const outlier = findOutlier(registry);
  const third = "OUTLIER id=" + (outlier.pid === null ? "none" : outlier.pid)
    + " deviation=" + outlier.deviation;
  return [first, second, third];
}

module.exports = {
  meanInteger, medianInteger, nearestRank, findOutlier, renderReport,
};
