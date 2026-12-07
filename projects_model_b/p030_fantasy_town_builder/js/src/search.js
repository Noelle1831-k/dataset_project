"use strict";

const domain = require("./domain");
const { compareId } = require("./registry");

function createSearch(registry) {
  function filtered(kind, tier) {
    const result = [];
    for (const item of registry.items()) {
      if (kind !== "all" && item.type !== kind) continue;
      if (tier !== 0 && item.tier !== tier) continue;
      result.push(item);
    }
    return result;
  }

  function ordered(items, sortKey, descending) {
    const result = items.slice().sort(compareId);
    if (sortKey === "id") {
      result.sort((left, right) => descending ? compareId(right, left) : compareId(left, right));
    } else if (sortKey === "tier") {
      result.sort((left, right) => descending ? right.tier - left.tier : left.tier - right.tier);
    } else {
      result.sort((left, right) => {
        const delta = domain.buildingValue(left) - domain.buildingValue(right);
        return descending ? -delta : delta;
      });
    }
    return result;
  }

  function leaderboard(limit) {
    const result = registry.items().slice().sort(compareId);
    result.sort((left, right) => domain.buildingValue(right) - domain.buildingValue(left));
    result.sort((left, right) => right.tier - left.tier);
    return result.slice(0, limit);
  }

  function topValue() {
    let top = 0;
    for (const item of registry.items()) {
      top = Math.max(top, domain.buildingValue(item));
    }
    return top;
  }

  return { filtered, ordered, leaderboard, topValue };
}

module.exports = { createSearch };
