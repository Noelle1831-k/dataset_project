"use strict";

const domain = require("./domain");

function assetMatches(asset, kind, status, minRisk, maxRisk) {
  if (kind !== undefined && asset.kind !== kind) {
    return false;
  }
  if (status !== undefined && domain.statusOf(asset) !== status) {
    return false;
  }
  const risk = domain.riskOf(asset);
  if (minRisk !== undefined && risk < minRisk) {
    return false;
  }
  if (maxRisk !== undefined && risk >= maxRisk) {
    return false;
  }
  return true;
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function filterAssets(registry, kind, status, minRisk, maxRisk) {
  const selected = [];
  for (const asset of registry.allAssets()) {
    if (assetMatches(asset, kind, status, minRisk, maxRisk)) {
      selected.push(asset);
    }
  }
  selected.sort((left, right) => compareIds(left.assetId, right.assetId));
  return selected;
}

function leaderboardAssets(registry, limit) {
  if (registry.size() === 0) {
    return [];
  }
  const ranked = registry.allAssets().slice();
  ranked.sort((left, right) => {
    const gap = domain.riskOf(right) - domain.riskOf(left);
    return gap !== 0 ? gap : compareIds(left.assetId, right.assetId);
  });
  return ranked.slice(0, limit);
}

function riskExtremes(registry) {
  if (registry.size() === 0) {
    return { min: 0, max: 0 };
  }
  const scores = registry.allAssets().map((asset) => domain.riskOf(asset));
  return { min: Math.min(...scores), max: Math.max(...scores) };
}

module.exports = { assetMatches, filterAssets, leaderboardAssets, riskExtremes };
