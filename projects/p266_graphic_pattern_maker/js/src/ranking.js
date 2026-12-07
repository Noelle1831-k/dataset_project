"use strict";

const TOP_LIMIT = 3;

function histogram(canvas) {
  const counts = new Map();
  if (canvas === null) {
    return counts;
  }
  for (let i = 0; i < canvas.cells.length; i += 1) {
    const value = canvas.cells[i];
    if (value === 0) {
      continue;
    }
    if (counts.has(value)) {
      counts.set(value, counts.get(value) + 1);
    } else {
      counts.set(value, 1);
    }
  }
  return counts;
}

function rankColors(counts) {
  const entries = [];
  counts.forEach((count, color) => {
    entries.push([color, count]);
  });
  entries.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    return left[0] - right[0];
  });
  return entries;
}

function topColors(counts, limit) {
  const ranked = rankColors(counts);
  if (limit <= 0) {
    return [];
  }
  if (limit > ranked.length) {
    return ranked;
  }
  return ranked.slice(0, limit);
}

function rankLine(counts) {
  const parts = [];
  const chosen = topColors(counts, TOP_LIMIT);
  for (let i = 0; i < chosen.length; i += 1) {
    parts.push(chosen[i][0] + ":" + chosen[i][1]);
  }
  if (parts.length === 0) {
    return "RANK none";
  }
  return "RANK " + parts.join(" ");
}

module.exports = { TOP_LIMIT, histogram, rankColors, topColors, rankLine };
