"use strict";

const domain = require("./domain");

function createRegistry() {
  const items = new Map();

  function put(asset) {
    const existed = items.has(asset.assetId);
    items.set(asset.assetId, asset);
    return !existed;
  }

  function get(assetId) {
    return items.get(assetId);
  }

  function contains(assetId) {
    return items.has(assetId);
  }

  function remove(assetId) {
    return items.delete(assetId);
  }

  function allAssets() {
    return Array.from(items.values());
  }

  function size() {
    return items.size;
  }

  function alertCount() {
    let total = 0;
    for (const asset of items.values()) {
      if (domain.statusOf(asset) === "ALERT") {
        total += 1;
      }
    }
    return total;
  }

  function stateCounts() {
    let safe = 0;
    let watch = 0;
    let alert = 0;
    for (const asset of items.values()) {
      const status = domain.statusOf(asset);
      if (status === "SAFE") {
        safe += 1;
      } else if (status === "WATCH") {
        watch += 1;
      } else {
        alert += 1;
      }
    }
    return { safe, watch, alert };
  }

  function findId(assetId) {
    return items.has(assetId) ? items.get(assetId) : undefined;
  }

  return { put, get, contains, remove, allAssets, size, alertCount, stateCounts, findId };
}

module.exports = { createRegistry };
