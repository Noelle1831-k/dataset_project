"use strict";

function damagePredicate(minDamage) {
  return (hero) => hero.totalDamage >= minDamage;
}

function filterHeroes(heroes, predicate) {
  const selected = [];
  for (const hero of heroes) {
    if (predicate(hero)) selected.push(hero);
  }
  return selected;
}

function compareHeroes(left, right) {
  if (left.totalDamage !== right.totalDamage) {
    return left.totalDamage > right.totalDamage ? -1 : 1;
  }
  if (left.power !== right.power) {
    return left.power > right.power ? -1 : 1;
  }
  if (left.hid < right.hid) return -1;
  if (left.hid > right.hid) return 1;
  return 0;
}

function topHeroes(registry, limit, minDamage) {
  const candidates = filterHeroes(registry.allHeroes(), damagePredicate(minDamage));
  candidates.sort(compareHeroes);
  if (candidates.length > limit) return candidates.slice(0, limit);
  return candidates;
}

module.exports = {
  damagePredicate: damagePredicate,
  filterHeroes: filterHeroes,
  compareHeroes: compareHeroes,
  topHeroes: topHeroes,
};
