"use strict";

const storeMod = require("./store");

function metricValue(store, item, metric) {
  const area = storeMod.clippedArea(store, item);
  if (metric === "area") {
    return area;
  }
  if (metric === "weight") {
    return area * item.opacity;
  }
  if (metric === "opacity") {
    return item.opacity;
  }
  return item.size;
}

function rankedItems(store, metric, layer) {
  const candidates = [];
  const items = storeMod.allItems(store);
  for (let i = 0; i < items.length; i += 1) {
    const item = items[i];
    if (layer >= 0 && item.layer !== layer) {
      continue;
    }
    candidates.push([metricValue(store, item, metric), item.id]);
  }
  candidates.sort((left, right) => {
    if (left[0] !== right[0]) {
      return right[0] - left[0];
    }
    if (left[1] < right[1]) {
      return -1;
    }
    return left[1] > right[1] ? 1 : 0;
  });
  return candidates;
}

function topItems(store, metric, k, layer) {
  return rankedItems(store, metric, layer).slice(0, k);
}

module.exports = { metricValue, rankedItems, topItems };
