"use strict";

const { leaderboard } = require("./search");

function evaluateMetrics(registry) {
  function compute() {
    const totals = registry.totals();
    const count = registry.layers.size;
    if (count === 0) {
      return { layers: 0, strokes: 0, erases: 0, coverage: 0, mean: 0, median: 0, max: 0 };
    }
    const values = Array.from(registry.layers.values())
      .map((layer) => layer.coverage).sort((a, b) => a - b);
    const middle = Math.floor(count / 2);
    const median = count % 2 === 0
      ? Math.floor((values[middle - 1] + values[middle]) / 2)
      : values[middle];
    return {
      layers: count,
      strokes: totals.strokes,
      erases: totals.erases,
      coverage: totals.coverage,
      mean: Math.floor(totals.coverage / count),
      median,
      max: values[values.length - 1],
    };
  }

  function render(topCount) {
    const stats = compute();
    const lines = ["STATS layers=" + stats.layers + " strokes=" + stats.strokes
      + " erases=" + stats.erases + " coverage=" + stats.coverage
      + " mean=" + stats.mean + " median=" + stats.median + " max=" + stats.max];
    leaderboard(registry, topCount).forEach((layer, index) => {
      lines.push("TOP " + (index + 1) + " id=" + layer.layerId
        + " coverage=" + layer.coverage + " z=" + layer.z);
    });
    return lines;
  }

  return { compute, render };
}

module.exports = { evaluateMetrics };
