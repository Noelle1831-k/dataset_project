"use strict";

const { CARS, netOf } = require("./domain");
const { compareIds } = require("./registry");

function filterRacers(registry, predicates = {}) {
  const { status, car, minNet } = predicates;
  const matches = [];
  for (const racer of registry.all()) {
    if (status !== undefined && status !== null && racer.status !== status) continue;
    if (car !== undefined && car !== null && racer.car !== car) continue;
    if (minNet !== undefined && minNet !== null && netOf(racer) < minNet) continue;
    matches.push(racer);
  }
  return matches;
}

function leaderRows(registry, metric = "net", limit = 5) {
  let rows;
  let valueOf;
  if (metric === "best") {
    rows = registry.all().filter((racer) => racer.runs > 0);
    rows.sort((a, b) => a.bestMs - b.bestMs || compareIds(a.id, b.id));
    valueOf = (racer) => racer.bestMs;
  } else if (metric === "runs") {
    rows = registry.all();
    rows.sort((a, b) => b.runs - a.runs || compareIds(a.id, b.id));
    valueOf = (racer) => racer.runs;
  } else {
    rows = registry.all();
    rows.sort((a, b) => netOf(b) - netOf(a) || compareIds(a.id, b.id));
    valueOf = (racer) => netOf(racer);
  }
  return rows.slice(0, limit).map((racer) => ({ racer, value: valueOf(racer) }));
}

function carOfField(registry) {
  if (registry.size() === 0) return "NONE";
  const counts = {};
  for (const car of CARS) counts[car] = 0;
  for (const racer of registry.all()) counts[racer.car] += 1;
  const ordered = CARS.slice().sort((a, b) => counts[b] - counts[a] || compareIds(a, b));
  return ordered[0];
}

module.exports = { filterRacers, leaderRows, carOfField };
