"use strict";

const { ACTIVE, CLEARED } = require("./domain");

function metricValue(pilot, metric) {
  if (metric === "score") return pilot.score;
  if (metric === "kills") return pilot.kills;
  if (metric === "hull") return pilot.hull;
  throw new RangeError("metric");
}

function rankPilots(pilots, metric, limit) {
  const ordered = pilots.slice().sort((left, right) => {
    const delta = metricValue(right, metric) - metricValue(left, metric);
    if (delta !== 0) return delta;
    if (left.ident < right.ident) return -1;
    if (left.ident > right.ident) return 1;
    return 0;
  });
  return ordered.slice(0, limit);
}

function activePilots(pilots) {
  return pilots.filter((pilot) => pilot.status === ACTIVE && pilot.hull > 0);
}

function openSectors(sectors) {
  return sectors.filter((sector) => sector.status !== CLEARED);
}

function countStatus(items, status) {
  let total = 0;
  for (const item of items) {
    if (item.status === status) total += 1;
  }
  return total;
}

function totalPower(pilots) {
  let total = 0;
  for (const pilot of pilots) {
    total += pilot.ship * pilot.hull;
  }
  return total;
}

module.exports = {
  metricValue, rankPilots, activePilots, openSectors, countStatus, totalPower,
};
