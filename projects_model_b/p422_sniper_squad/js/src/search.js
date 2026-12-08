"use strict";
// Range filtering and canonical descending leaderboards.

const FIELDS = {
  skill: (sniper) => sniper.skill,
  stealth: (sniper) => sniper.stealth,
  cleared: (sniper) => sniper.cleared,
};

function fieldSelector(name) {
  const selector = FIELDS[name];
  if (selector === undefined) throw new Error("range");
  return selector;
}

function compareSnipers(selector, descending) {
  return (left, right) => {
    const a = selector(left);
    const b = selector(right);
    if (a !== b) return descending ? b - a : a - b;
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
  };
}

function selectSnipers(snipers, field, low, high, descending, limit) {
  const selector = fieldSelector(field);
  const matches = snipers.filter((sniper) => {
    const value = selector(sniper);
    return value >= low && value <= high;
  });
  matches.sort(compareSnipers(selector, descending));
  return { total: matches.length, page: matches.slice(0, limit) };
}

function leaderboard(snipers, field, limit) {
  const selector = fieldSelector(field);
  const ordered = snipers.slice();
  ordered.sort(compareSnipers(selector, true));
  return { total: ordered.length, page: ordered.slice(0, limit) };
}

module.exports = { fieldSelector, selectSnipers, leaderboard };
