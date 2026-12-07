"use strict";

function rankKey(item) {
  return [-item.revenue, item.sourceId];
}

function compareRank(left, right) {
  if (left.revenue !== right.revenue) return right.revenue - left.revenue;
  return left.sourceId < right.sourceId ? -1 : left.sourceId > right.sourceId ? 1 : 0;
}

function inRange(item, low, high) {
  return item.revenue >= low && item.revenue <= high;
}

function filterSources(sources, category, low, high) {
  return sources
    .filter((item) => inRange(item, low, high))
    .filter((item) => category === undefined || item.category === category)
    .sort(compareRank);
}

function topRows(sources, limit) {
  if (limit <= 0) return [];
  return sources.slice().sort(compareRank).slice(0, limit);
}

function byCategory(sources, category) {
  return sources.filter((item) => item.category === category);
}

module.exports = { rankKey, compareRank, inRange, filterSources, topRows, byCategory };
