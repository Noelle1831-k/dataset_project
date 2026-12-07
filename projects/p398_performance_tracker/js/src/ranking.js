"use strict";

const storeModule = require("./store");

function buildRanking(store, metric) {
  const rows = [];
  for (const athlete of store.allRecords()) {
    rows.push({ value: storeModule.metricValue(athlete, metric), athlete });
  }
  rows.sort((left, right) => {
    if (left.value !== right.value) {
      return right.value - left.value;
    }
    return left.athlete.id - right.athlete.id;
  });
  return rows;
}

function topRecords(store, limit, metric) {
  const rows = buildRanking(store, metric);
  return rows.slice(0, limit);
}

function rankOf(store, athleteId, metric) {
  const rows = buildRanking(store, metric);
  let position = 0;
  for (const row of rows) {
    position += 1;
    if (row.athlete.id === athleteId) {
      return position;
    }
  }
  return 0;
}

module.exports = { buildRanking, topRecords, rankOf };
