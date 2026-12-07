"use strict";

const store = require("./store");

function typeHistogram(state) {
  const counts = new Map();
  for (const bodyId of store.sortedIds(state)) {
    const bodyType = state.bodies.get(bodyId).type;
    if (counts.has(bodyType)) {
      counts.set(bodyType, counts.get(bodyType) + 1);
    } else {
      counts.set(bodyType, 1);
    }
  }
  return counts;
}

function statsRows(state) {
  const total = store.count(state);
  if (total === 0) {
    return [
      "COUNT 0",
      "DIST_TOTAL 0",
      "DIST_MEAN 0",
      "RADIUS_MEDIAN 0",
      "MOONS_TOTAL 0",
      "TOP_TYPE none",
      "END 0",
    ];
  }
  let totalDist = 0;
  let totalMoons = 0;
  const radii = [];
  for (const bodyId of store.sortedIds(state)) {
    const body = state.bodies.get(bodyId);
    totalDist += body.dist;
    totalMoons += body.moons;
    radii.push(body.radius);
  }
  radii.sort((left, right) => left - right);
  const median = radii[(total - 1) >> 1];
  const counts = typeHistogram(state);
  const candidates = Array.from(counts.keys()).sort((left, right) => {
    const delta = counts.get(right) - counts.get(left);
    if (delta !== 0) {
      return delta;
    }
    if (left < right) {
      return -1;
    }
    if (left > right) {
      return 1;
    }
    return 0;
  });
  const topType = candidates[0];
  return [
    "COUNT " + total,
    "DIST_TOTAL " + totalDist,
    "DIST_MEAN " + Math.floor(totalDist / total),
    "RADIUS_MEDIAN " + median,
    "MOONS_TOTAL " + totalMoons,
    "TOP_TYPE " + topType,
    "END " + total,
  ];
}

module.exports = { typeHistogram, statsRows };
