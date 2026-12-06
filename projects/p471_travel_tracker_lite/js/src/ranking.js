"use strict";

// Deterministic top-K ranking with a three-part tie-break key.

const { MAX_TRIPS } = require("./store");

const MAX_K = MAX_TRIPS;

function rankKeyCompare(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.budget !== right.budget) {
    return left.budget - right.budget;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function clampK(requested, available) {
  if (requested < 0) {
    return 0;
  }
  if (requested > available) {
    return available;
  }
  return requested;
}

function selectTop(store, k) {
  const ranked = store.trips.slice().sort(rankKeyCompare);
  const limit = clampK(k, ranked.length);
  return ranked.slice(0, limit);
}

function renderTop(store, k) {
  const lines = [];
  let pos = 1;
  const rows = selectTop(store, k);
  for (let i = 0; i < rows.length; i += 1) {
    const trip = rows[i];
    lines.push("RANK " + pos + " " + trip.id + " " + trip.score + " " + trip.budget);
    pos += 1;
  }
  lines.push("TOPN " + lines.length);
  return lines;
}

module.exports = { MAX_K, rankKeyCompare, clampK, selectTop, renderTop };
