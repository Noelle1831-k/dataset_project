"use strict";

const { filterAssets } = require("./query");

function compareAssets(left, right) {
  if (left.weight !== right.weight) {
    return left.weight > right.weight ? -1 : 1;
  }
  if (left.assetId < right.assetId) {
    return -1;
  }
  if (left.assetId > right.assetId) {
    return 1;
  }
  return 0;
}

function sortAssets(assets) {
  const ordered = assets.slice();
  ordered.sort(compareAssets);
  return ordered;
}

function rankAssets(store, limit, tag = "*") {
  const candidates = sortAssets(filterAssets(store, "*", tag));
  if (limit < candidates.length) {
    return candidates.slice(0, limit);
  }
  return candidates;
}

function rankLines(store, limit, tag = "*") {
  const selected = rankAssets(store, limit, tag);
  const lines = [`OK RANK ${selected.length}`];
  let position = 1;
  for (const asset of selected) {
    lines.push(`RANK ${position} ${asset.assetId} ${asset.weight}`);
    position += 1;
  }
  return lines;
}

module.exports = { compareAssets, sortAssets, rankAssets, rankLines };
