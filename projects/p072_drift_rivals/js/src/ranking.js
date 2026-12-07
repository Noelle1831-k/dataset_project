"use strict";

// Deterministic multi-key ranking over car records.

function sortKey(car) {
  return [-car.best, car.damage, car.cid];
}

function compareCars(a, b) {
  const ka = sortKey(a);
  const kb = sortKey(b);
  for (let i = 0; i < ka.length; i += 1) {
    if (ka[i] < kb[i]) {
      return -1;
    }
    if (ka[i] > kb[i]) {
      return 1;
    }
  }
  return 0;
}

function rankedCars(world) {
  const picks = [];
  for (const cid of world.orderedIds()) {
    picks.push(world.cars[String(cid)]);
  }
  if (picks.length === 0) {
    return [];
  }
  picks.sort(compareCars);
  return picks;
}

function leader(world) {
  const picks = rankedCars(world);
  if (picks.length === 0) {
    return null;
  }
  return picks[0];
}

function topBest(world, limit) {
  if (limit <= 0) {
    return [];
  }
  const picks = rankedCars(world);
  let cap = limit;
  if (cap > picks.length) {
    cap = picks.length;
  }
  return picks.slice(0, cap);
}

module.exports = { sortKey, compareCars, rankedCars, leader, topBest };
