"use strict";

const { ideasOnPage } = require("./query");

function pageStatistics(store, page) {
  const ideas = ideasOnPage(store, page);
  const count = ideas.length;
  if (count === 0) {
    return {
      count: 0, sum: 0, avg: 0, median: 0, min: 0, max: 0,
      colors: 0, idea: 0, map: 0, flow: 0, diagram: 0,
    };
  }
  let total = 0;
  const weights = [];
  const colors = new Set();
  const kinds = { idea: 0, map: 0, flow: 0, diagram: 0 };
  for (const idea of ideas) {
    total += idea.weight;
    weights.push(idea.weight);
    colors.add(idea.color);
    kinds[idea.kind] += 1;
  }
  weights.sort((a, b) => a - b);
  const median = count % 2 === 1
    ? weights[Math.floor(count / 2)]
    : weights[count / 2 - 1];
  return {
    count,
    sum: total,
    avg: Math.floor(total / count),
    median,
    min: weights[0],
    max: weights[weights.length - 1],
    colors: colors.size,
    idea: kinds.idea,
    map: kinds.map,
    flow: kinds.flow,
    diagram: kinds.diagram,
  };
}

function formatStats(store, page) {
  const stats = pageStatistics(store, page);
  return "STATS " + [
    stats.count, stats.sum, stats.avg, stats.median, stats.min, stats.max,
    stats.colors, stats.idea, stats.map, stats.flow, stats.diagram,
  ].join(" ");
}

module.exports = { pageStatistics, formatStats };
