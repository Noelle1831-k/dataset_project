"use strict";

function medianSize(sizes) {
  if (sizes.length === 0) {
    return 0;
  }
  const ordered = sizes.slice().sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function catalogStats(store) {
  const items = store.all();
  let sumSize = 0;
  let sumUses = 0;
  const sizes = [];
  for (const item of items) {
    sumSize += item.size;
    sumUses += item.uses;
    sizes.push(item.size);
  }
  const avg = items.length > 0 ? Math.floor(sumSize / items.length) : 0;
  return [items.length, sumSize, avg, medianSize(sizes), sumUses,
    store.uniqueLanguages(), store.uniqueTags()];
}

function formatStats(values) {
  return "STAT " + values.join(" ");
}

module.exports = { medianSize, catalogStats, formatStats };
