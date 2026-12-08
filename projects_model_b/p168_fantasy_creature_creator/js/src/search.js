"use strict";

const domain = require("./domain");

const SORT_KEYS = ["score", "rarity", "gen"];
const ORDERS = ["asc", "desc"];

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function primaryValue(creature, scoreValue, sortKey) {
  if (sortKey === "rarity") {
    return domain.rarity(creature);
  }
  if (sortKey === "gen") {
    return creature.gen;
  }
  return scoreValue;
}

function select(creatures, options) {
  const rows = [];
  for (const creature of creatures) {
    const value = domain.score(creature);
    if (options.cid !== null && creature.cid !== options.cid) {
      continue;
    }
    if (options.species !== null && creature.species !== options.species) {
      continue;
    }
    if (options.minScore !== null && value < options.minScore) {
      continue;
    }
    if (options.maxScore !== null && value > options.maxScore) {
      continue;
    }
    rows.push({ creature, value });
  }
  rows.sort((left, right) => {
    let first = primaryValue(left.creature, left.value, options.sortKey);
    let second = primaryValue(right.creature, right.value, options.sortKey);
    if (options.descending) {
      first = -first;
      second = -second;
    }
    const byPrimary = first - second;
    if (byPrimary !== 0) {
      return byPrimary;
    }
    const byName = compareText(left.creature.name, right.creature.name);
    if (byName !== 0) {
      return byName;
    }
    return compareText(left.creature.cid, right.creature.cid);
  });
  let limited = rows;
  if (options.limit > 0) {
    limited = rows.slice(0, options.limit);
  }
  return limited.map((row) => row.creature);
}

function leaderboard(creatures, k) {
  const rows = creatures.slice();
  rows.sort((left, right) => {
    const byScore = domain.score(right) - domain.score(left);
    if (byScore !== 0) {
      return byScore;
    }
    const byName = compareText(left.name, right.name);
    if (byName !== 0) {
      return byName;
    }
    return compareText(left.cid, right.cid);
  });
  return rows.slice(0, k);
}

function renderFilter(creatures) {
  const lines = [];
  for (const creature of creatures) {
    lines.push(domain.describe(creature));
  }
  lines.push(`FILTER matched=${creatures.length}`);
  return lines;
}

function renderLeaderboard(creatures) {
  const lines = [];
  let position = 1;
  for (const creature of creatures) {
    lines.push(`RANK pos=${position} id=${creature.cid} score=${domain.score(creature)}`);
    position += 1;
  }
  lines.push(`LEADERBOARD count=${creatures.length}`);
  return lines;
}

module.exports = {
  SORT_KEYS,
  ORDERS,
  compareText,
  select,
  leaderboard,
  renderFilter,
  renderLeaderboard,
};
