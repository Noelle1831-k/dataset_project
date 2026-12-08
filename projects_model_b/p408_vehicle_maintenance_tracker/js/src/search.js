"use strict";

// Predicate filtering, deterministic sorting, and top-K ranking.

function dueKey(vehicle, engine) {
  const { remaining } = engine.inspectDue(vehicle);
  return [remaining, vehicle.id];
}

function compareDue(left, right, engine) {
  const a = dueKey(left, engine);
  const b = dueKey(right, engine);
  if (a[0] !== b[0]) {
    return a[0] - b[0];
  }
  return a[1] < b[1] ? -1 : a[1] > b[1] ? 1 : 0;
}

function sortedByDue(vehicles, engine) {
  return vehicles.slice().sort((left, right) => compareDue(left, right, engine));
}

function historyRecords(vehicle) {
  return vehicle.records
    .slice()
    .sort((left, right) => right.seq - left.seq);
}

function inYearRange(vehicle, yearMin, yearMax) {
  return vehicle.year >= yearMin && vehicle.year <= yearMax;
}

function matchingRecords(vehicle, kind) {
  if (kind === null) {
    return vehicle.records.slice();
  }
  return vehicle.records.filter((record) => record.kind === kind);
}

function selectReportVehicles(vehicles, yearMin, yearMax, kind) {
  return vehicles.filter((vehicle) => {
    if (!inYearRange(vehicle, yearMin, yearMax)) {
      return false;
    }
    return kind === null || matchingRecords(vehicle, kind).length > 0;
  });
}

function rankLeaderboard(vehicles, kind, limit) {
  const rows = vehicles.map((vehicle) => {
    const records = matchingRecords(vehicle, kind);
    return {
      id: vehicle.id,
      services: kind === null ? vehicle.services : records.length,
      cost: kind === null
        ? vehicle.cost
        : records.reduce((total, record) => total + record.cost, 0),
    };
  });
  rows.sort((left, right) => {
    if (left.services !== right.services) {
      return right.services - left.services;
    }
    if (left.cost !== right.cost) {
      return right.cost - left.cost;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  return rows.slice(0, limit);
}

function collectCosts(vehicles, kind) {
  const costs = [];
  for (const vehicle of vehicles) {
    for (const record of matchingRecords(vehicle, kind)) {
      costs.push(record.cost);
    }
  }
  return costs;
}

module.exports = {
  sortedByDue,
  historyRecords,
  inYearRange,
  matchingRecords,
  selectReportVehicles,
  rankLeaderboard,
  collectCosts,
};
