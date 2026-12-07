"use strict";
// Predicate scans, nearest lookups, and ranked threat selection.

function isFragile(enemy) {
  return enemy.hp <= 10;
}

function nearest(state) {
  const ordered = state.enemies.slice().sort((left, right) => {
    if (left.distance !== right.distance) return left.distance - right.distance;
    return left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0;
  });
  return ordered.length ? ordered[0] : null;
}

function hpInRange(state, low, high) {
  return state.enemies.filter((item) => item.hp >= low && item.hp <= high);
}

function topThreat(state, limit = 1) {
  return state.enemies.slice().sort((left, right) => {
    if (left.speed !== right.speed) return right.speed - left.speed;
    return left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0;
  }).slice(0, limit);
}

function median(values) {
  if (values.length === 0) return 0;
  const data = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(data.length / 2);
  return data.length % 2 === 1 ? data[middle] : Math.floor((data[middle - 1] + data[middle]) / 2);
}

module.exports = { isFragile, nearest, hpInRange, topThreat, median };
