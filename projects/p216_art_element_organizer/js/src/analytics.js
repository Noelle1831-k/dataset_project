"use strict";

const { filterAssets } = require("./query");

function summarize(store, category = "*") {
  const assets = filterAssets(store, category, "*");
  let total = 0;
  let minimum = 0;
  let maximum = 0;
  const tagCounts = new Map();
  for (let index = 0; index < assets.length; index += 1) {
    const asset = assets[index];
    total += asset.weight;
    if (index === 0 || asset.weight < minimum) {
      minimum = asset.weight;
    }
    if (index === 0 || asset.weight > maximum) {
      maximum = asset.weight;
    }
    for (const tag of asset.tags) {
      const previous = tagCounts.get(tag) || 0;
      tagCounts.set(tag, previous + 1);
    }
  }
  const count = assets.length;
  const mean = count > 0 ? Math.floor(total / count) : 0;
  return { count, total, mean, min: minimum, max: maximum, tags: tagCounts };
}

function statsLines(store, category = "*") {
  const report = summarize(store, category);
  const lines = [
    `OK STATS ${report.count} ${report.total} ${report.mean} ${report.min} ${report.max}`,
  ];
  const entries = Array.from(report.tags.entries());
  entries.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    return left[0] < right[0] ? -1 : left[0] > right[0] ? 1 : 0;
  });
  for (const entry of entries) {
    lines.push(`TAGCOUNT ${entry[0]} ${entry[1]}`);
  }
  return lines;
}

module.exports = { summarize, statsLines };
