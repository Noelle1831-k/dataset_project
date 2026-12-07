"use strict";

const DIRECTIONS = ["UP", "DOWN", "FLAT", "ALL"];

function classify(score) {
  if (score >= 100) {
    return "UP";
  }
  if (score <= -100) {
    return "DOWN";
  }
  return "FLAT";
}

function normalize(direction) {
  return DIRECTIONS.includes(direction) ? direction : null;
}

function accepts(score, direction) {
  if (!DIRECTIONS.includes(direction)) {
    return false;
  }
  return direction === "ALL" || classify(score) === direction;
}

function collect(entries, direction) {
  const result = [];
  for (const entry of entries) {
    if (accepts(entry.trend.score, direction)) {
      result.push(entry);
    }
  }
  return result;
}

function orderKey(entry, direction) {
  const trend = entry.trend;
  const ident = entry.series.id;
  if (direction === "DOWN") {
    return [trend.score, trend.vol, ident];
  }
  return [-trend.score, trend.vol, ident];
}

module.exports = { DIRECTIONS, classify, normalize, accepts, collect, orderKey };
