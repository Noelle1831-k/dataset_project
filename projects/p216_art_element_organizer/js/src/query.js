"use strict";

function matches(asset, category, tag) {
  if (category !== "*" && asset.category !== category) {
    return false;
  }
  if (tag !== "*" && !asset.tags.includes(tag)) {
    return false;
  }
  return true;
}

function filterAssets(store, category = "*", tag = "*") {
  const selected = [];
  for (const asset of store.ordered()) {
    if (matches(asset, category, tag)) {
      selected.push(asset);
    }
  }
  return selected;
}

function findByCategory(store, category) {
  const bucket = [];
  for (const asset of store.ordered()) {
    if (asset.category === category) {
      bucket.push(asset);
    }
  }
  return bucket;
}

function countWithTag(store, tag) {
  let total = 0;
  for (const asset of store.ordered()) {
    if (asset.tags.includes(tag)) {
      total += 1;
    }
  }
  return total;
}

module.exports = { matches, filterAssets, findByCategory, countWithTag };
