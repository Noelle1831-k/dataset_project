"use strict";

function subset(store, category) {
  if (category === "*") {
    return store;
  }
  return store.filter((item) => item.category === category);
}

function median(sortedValues) {
  const count = sortedValues.length;
  if (count === 0) {
    return 0;
  }
  const mid = Math.floor(count / 2);
  if (count % 2 === 1) {
    return sortedValues[mid];
  }
  return Math.floor((sortedValues[mid - 1] + sortedValues[mid]) / 2);
}

function buildStats(store, category) {
  const items = subset(store, category);
  const count = items.length;
  let total = 0;
  let favorites = 0;
  let tagTotal = 0;
  const categories = {};
  const strengths = [];
  for (let idx = 0; idx < items.length; idx += 1) {
    const item = items[idx];
    total += item.strength;
    strengths.push(item.strength);
    favorites += item.favorite;
    tagTotal += item.tags.length;
    const seen = categories[item.category] || 0;
    categories[item.category] = seen + 1;
  }
  strengths.sort((left, right) => left - right);
  const mean = count > 0 ? Math.floor(total / count) : 0;
  let topName = "NONE";
  let topCount = 0;
  const names = Object.keys(categories).sort();
  for (let idx = 0; idx < names.length; idx += 1) {
    const name = names[idx];
    if (categories[name] > topCount) {
      topName = name;
      topCount = categories[name];
    }
  }
  return [
    "COUNT " + count,
    "TOTAL_STRENGTH " + total,
    "MEAN_STRENGTH " + mean,
    "MEDIAN_STRENGTH " + median(strengths),
    "MIN_STRENGTH " + (count > 0 ? strengths[0] : 0),
    "MAX_STRENGTH " + (count > 0 ? strengths[count - 1] : 0),
    "FAVORITES " + favorites,
    "TAG_TOTAL " + tagTotal,
    "CATEGORIES " + names.length,
    "TOP_CATEGORY " + topName + " " + topCount,
  ];
}

module.exports = {
  subset,
  median,
  buildStats,
};
