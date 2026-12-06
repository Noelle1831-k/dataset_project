"use strict";

// Layered-journey planner and departure filtering.

const CRITERIA = ["TIME", "FARE", "DIST"];

function orderKey(criterion, totals) {
  const minutes = totals[0];
  const fare = totals[1];
  const dist = totals[2];
  const hops = totals[3];
  if (criterion === "FARE") {
    return [fare, minutes, dist, hops];
  }
  if (criterion === "DIST") {
    return [dist, minutes, fare, hops];
  }
  return [minutes, fare, dist, hops];
}

function vectorLess(left, right) {
  for (let index = 0; index < left.length; index += 1) {
    if (left[index] !== right[index]) {
      return left[index] < right[index];
    }
  }
  return false;
}

function pathLess(left, right) {
  const limit = Math.min(left.length, right.length);
  for (let index = 0; index < limit; index += 1) {
    if (left[index] !== right[index]) {
      return left[index] < right[index];
    }
  }
  return left.length < right.length;
}

function better(criterion, totals, path, otherTotals, otherPath) {
  const left = orderKey(criterion, totals);
  const right = orderKey(criterion, otherTotals);
  if (vectorLess(left, right)) {
    return true;
  }
  if (vectorLess(right, left)) {
    return false;
  }
  return pathLess(path, otherPath);
}

function planJourney(store, src, dst, criterion, maxHops) {
  const layers = [Object.create(null)];
  layers[0][src] = { totals: [0, 0, 0, 0], path: [] };
  for (let hop = 1; hop <= maxHops; hop += 1) {
    const previous = layers[hop - 1];
    const current = Object.create(null);
    for (const routeId of store.routeIds()) {
      const route = store.routes[routeId];
      const base = previous[route.from];
      if (base === undefined) {
        continue;
      }
      const totals = [
        base.totals[0] + route.minutes,
        base.totals[1] + route.fare,
        base.totals[2] + route.dist,
        hop,
      ];
      const path = base.path.concat([routeId]);
      const seen = current[route.to];
      if (seen === undefined || better(criterion, totals, path, seen.totals, seen.path)) {
        current[route.to] = { totals, path };
      }
    }
    layers.push(current);
  }
  let best = null;
  for (let hop = 0; hop <= maxHops; hop += 1) {
    const state = layers[hop][dst];
    if (state === undefined) {
      continue;
    }
    if (best === null || better(criterion, state.totals, state.path, best.totals, best.path)) {
      best = state;
    }
  }
  return best;
}

function departures(store, stopId, maxMinutes) {
  const rows = [];
  for (const routeId of store.routeIds()) {
    const route = store.routes[routeId];
    if (route.from !== stopId) {
      continue;
    }
    if (route.minutes > maxMinutes) {
      continue;
    }
    rows.push([route.minutes, route.fare, routeId, route.to, route.dist]);
  }
  rows.sort((left, right) => {
    if (left[0] !== right[0]) {
      return left[0] - right[0];
    }
    if (left[1] !== right[1]) {
      return left[1] - right[1];
    }
    if (left[2] < right[2]) {
      return -1;
    }
    return left[2] > right[2] ? 1 : 0;
  });
  return rows;
}

module.exports = { CRITERIA, orderKey, pathLess, planJourney, departures };
