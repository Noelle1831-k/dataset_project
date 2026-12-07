"use strict";

const storeModule = require("./store");

function filterRecords(store, metric, minimum = null) {
  const records = store.allRecords();
  if (minimum === null) {
    return records;
  }
  const matched = [];
  let index = 0;
  while (index < records.length) {
    const athlete = records[index];
    if (storeModule.metricValue(athlete, metric) >= minimum) {
      matched.push(athlete);
    }
    index += 1;
  }
  return matched;
}

function findByName(store, prefix) {
  const records = store.allRecords();
  const found = [];
  for (const athlete of records) {
    if (athlete.name.startsWith(prefix)) {
      found.push(athlete);
    }
  }
  return found;
}

function pageRecords(records, offset, limit) {
  if (offset < 0 || offset >= records.length || limit <= 0) {
    return [];
  }
  return records.slice(offset, offset + limit);
}

module.exports = { filterRecords, findByName, pageRecords };
