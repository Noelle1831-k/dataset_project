"use strict";

const analytics = require("./analytics");

function scoreOf(asset) {
  return analytics.assetScore(asset);
}

function compareAssets(left, right) {
  const leftScore = scoreOf(left);
  const rightScore = scoreOf(right);
  if (leftScore !== rightScore) {
    return rightScore - leftScore;
  }
  const leftArea = left.width * left.height;
  const rightArea = right.width * right.height;
  if (leftArea !== rightArea) {
    return rightArea - leftArea;
  }
  if (left.id === right.id) {
    return 0;
  }
  return left.id < right.id ? -1 : 1;
}

function orderAssets(assets) {
  return assets.slice().sort(compareAssets);
}

function matchesExport(asset, wanted) {
  if (wanted === null) {
    return true;
  }
  return asset.exports > 0 && asset.last_format === wanted;
}

function topAssets(state, count, wanted = null) {
  const filtered = state.assets.filter((asset) => matchesExport(asset, wanted));
  return orderAssets(filtered).slice(0, count);
}

module.exports = { scoreOf, compareAssets, orderAssets, matchesExport, topAssets };
