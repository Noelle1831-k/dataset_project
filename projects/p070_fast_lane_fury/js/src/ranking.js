"use strict";

const MAX_LIMIT = 100;
const DEFAULT_LIMIT = 10;

function compareRows(left, right) {
  if (left.ms !== right.ms) {
    return left.ms - right.ms;
  }
  if (left.car !== right.car) {
    return left.car < right.car ? -1 : 1;
  }
  return left.seq - right.seq;
}

function sortRows(rows) {
  rows.sort(compareRows);
  return rows;
}

function rankTrack(state, track, limit) {
  const rows = [];
  for (let i = 0; i < state.results.length; i += 1) {
    const res = state.results[i];
    if (res.track !== track) {
      continue;
    }
    rows.push(res);
  }
  const ordered = sortRows(rows);
  if (limit >= ordered.length) {
    return ordered;
  }
  return ordered.slice(0, limit);
}

function clampLimit(value) {
  if (value < 1) {
    return 1;
  }
  if (value > MAX_LIMIT) {
    return MAX_LIMIT;
  }
  return value;
}

function leader(state, track) {
  const rows = rankTrack(state, track, 1);
  if (rows.length === 0) {
    return null;
  }
  return rows[0];
}

module.exports = { MAX_LIMIT, DEFAULT_LIMIT, compareRows, sortRows, rankTrack, clampLimit, leader };
