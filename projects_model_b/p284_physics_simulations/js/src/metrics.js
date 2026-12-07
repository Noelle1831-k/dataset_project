"use strict";

// Statistical aggregation, percentile policy and canonical output strings.
const domain = require("./domain");

function medianValue(sortedValues) {
  const size = sortedValues.length;
  if (size === 0) return 0;
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) return sortedValues[middle];
  return Math.floor((sortedValues[middle - 1] + sortedValues[middle]) / 2);
}

function p90Value(sortedValues) {
  const size = sortedValues.length;
  if (size === 0) return 0;
  const rank = Math.floor((9 * size + 9) / 10);
  return sortedValues[rank - 1];
}

function evaluateMetrics(bodies, steps, time) {
  let mass = 0;
  let momentum = 0;
  let energyTotal = 0;
  const energies = [];
  bodies.forEach((body) => {
    mass += body.mass;
    momentum += body.mass * body.v;
    const value = domain.energy(body);
    energyTotal += value;
    energies.push(value);
  });
  energies.sort((a, b) => a - b);
  const mean = bodies.length === 0 ? 0 : Math.floor(energyTotal / bodies.length);
  const outliers = energies.filter((value) => value > 2 * mean).length;
  return { bodies: bodies.length, steps, time, mass, momentum,
    energy: energyTotal, mean, median: medianValue(energies),
    p90: p90Value(energies), outliers };
}

function renderBody(label, body) {
  return label + " id=" + body.ident + " mass=" + body.mass +
    " x=" + body.x + " v=" + body.v + " q=" + body.q +
    " ke=" + domain.energy(body);
}

function renderReport(stats) {
  const ordered = ["bodies", "steps", "time", "mass", "momentum", "energy",
    "mean", "median", "p90", "outliers"];
  return "REPORT " + ordered.map((key) => key + "=" + stats[key]).join(" ");
}

module.exports = { medianValue, p90Value, evaluateMetrics, renderBody, renderReport };
