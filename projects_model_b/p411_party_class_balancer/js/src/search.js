"use strict";

const { ROLE_ORDER, scoreOf } = require("./domain");

// Query algorithms: predicate scans, ranked slices and bounded enumeration.
function filterEntries(registry, role, minPower, maxCost) {
  const matches = [];
  for (const entry of registry.allItems()) {
    if (role !== "ALL" && entry.role !== role) {
      continue;
    }
    if (entry.power < minPower || entry.cost > maxCost) {
      continue;
    }
    matches.push(entry);
  }
  return matches;
}

function leaderboardEntries(registry, limit) {
  const ranked = registry.allItems();
  ranked.sort((left, right) => {
    const delta = scoreOf(right) - scoreOf(left);
    if (delta !== 0) {
      return delta;
    }
    return left.id < right.id ? -1 : (left.id > right.id ? 1 : 0);
  });
  return ranked.slice(0, limit);
}

function candidatePool(registry, role) {
  const pool = registry.allItems().filter((entry) => entry.role === role);
  pool.sort((left, right) => {
    const delta = scoreOf(right) - scoreOf(left);
    if (delta !== 0) {
      return delta;
    }
    if (left.cost !== right.cost) {
      return left.cost - right.cost;
    }
    return left.id < right.id ? -1 : (left.id > right.id ? 1 : 0);
  });
  return pool.slice(0, 4);
}

function idsBefore(left, right) {
  const common = Math.min(left.length, right.length);
  for (let index = 0; index < common; index += 1) {
    if (left[index] !== right[index]) {
      return left[index] < right[index];
    }
  }
  return left.length < right.length;
}

function isBetter(candidate, incumbent) {
  if (candidate.value !== incumbent.value) {
    return candidate.value > incumbent.value;
  }
  if (candidate.cost !== incumbent.cost) {
    return candidate.cost < incumbent.cost;
  }
  return idsBefore(candidate.members.map((entry) => entry.id),
    incumbent.members.map((entry) => entry.id));
}

function recommendParty(registry, budget) {
  const pools = ROLE_ORDER.map((role) => candidatePool(registry, role));
  let best = null;
  for (const tank of pools[0].length ? pools[0] : [null]) {
    for (const heal of pools[1].length ? pools[1] : [null]) {
      for (const dps of pools[2].length ? pools[2] : [null]) {
        for (const support of pools[3].length ? pools[3] : [null]) {
          const members = [tank, heal, dps, support].filter((entry) => entry !== null);
          if (members.length === 0) {
            continue;
          }
          const cost = members.reduce((total, entry) => total + entry.cost, 0);
          if (cost > budget) {
            continue;
          }
          let value = members.reduce((total, entry) => total + scoreOf(entry), 0);
          value += 50 * members.length;
          if (members.length === 4) {
            value += 300;
          }
          const candidate = { value, cost, members };
          if (best === null || isBetter(candidate, best)) {
            best = candidate;
          }
        }
      }
    }
  }
  return best;
}

module.exports = { filterEntries, leaderboardEntries, candidatePool, recommendParty };
