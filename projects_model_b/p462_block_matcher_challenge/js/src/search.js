"use strict";

function selectColorCells(repository, color) {
  return repository.cellsForColor(color);
}

function rankColors(counts) {
  const pairs = counts.map((count, color) => ({ color, count }));
  pairs.sort((left, right) => {
    if (left.count !== right.count) {
      return right.count - left.count;
    }
    return left.color - right.color;
  });
  return pairs;
}

function formatRanking(pairs, limit) {
  return pairs.slice(0, limit)
    .map((pair) => pair.color + ":" + pair.count)
    .join(",");
}

function nearestPercentile(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor(((ordered.length - 1) * percent) / 100);
  return ordered[index];
}

function medianValue(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

module.exports = {
  selectColorCells,
  rankColors,
  formatRanking,
  nearestPercentile,
  medianValue,
};
