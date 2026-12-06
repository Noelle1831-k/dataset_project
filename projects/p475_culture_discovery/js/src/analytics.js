"use strict";

const query = require("./query");
const storeModule = require("./store");

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function collectSubset(store, region, kind) {
  const chosen = [];
  for (const entry of store.items.values()) {
    if (query.matches(entry, region, kind, 0)) {
      chosen.push(entry);
    }
  }
  return chosen;
}

function computeStats(store, region, kind) {
  const chosen = collectSubset(store, region, kind);
  const count = chosen.length;
  if (count === 0) {
    return {
      count: 0, totalQuality: 0, avgQuality: 0, medianQuality: 0,
      maxQuality: 0, totalVisits: 0, avgVisits: 0, medianVisits: 0,
      regions: 0,
    };
  }
  const qualities = [];
  const visits = [];
  let totalQuality = 0;
  let totalVisits = 0;
  let maxQuality = 0;
  for (const entry of chosen) {
    qualities.push(entry.quality);
    visits.push(entry.visits);
    totalQuality += entry.quality;
    totalVisits += entry.visits;
    if (entry.quality > maxQuality) {
      maxQuality = entry.quality;
    }
  }
  return {
    count,
    totalQuality,
    avgQuality: Math.floor(totalQuality / count),
    medianQuality: lowerMedian(qualities),
    maxQuality,
    totalVisits,
    avgVisits: Math.floor(totalVisits / count),
    medianVisits: lowerMedian(visits),
    regions: storeModule.distinctRegions(chosen),
  };
}

function statsLine(stats) {
  return "STATS " + stats.count + " " + stats.totalQuality + " " +
    stats.avgQuality + " " + stats.medianQuality + " " +
    stats.maxQuality + " " + stats.totalVisits + " " +
    stats.avgVisits + " " + stats.medianVisits + " " + stats.regions;
}

module.exports = { lowerMedian, collectSubset, computeStats, statsLine };
