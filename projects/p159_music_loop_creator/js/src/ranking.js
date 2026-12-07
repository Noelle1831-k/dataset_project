"use strict";

const ORDERS = ["id", "beats", "bars"];

function compareId(a, b) {
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function orderTracks(tracks, order) {
  const copy = tracks.slice();
  if (order === "id") {
    return copy.sort(compareId);
  }
  if (order === "beats") {
    return copy.sort((a, b) => (b.beats - a.beats) || compareId(a, b));
  }
  return copy.sort((a, b) => (b.bars - a.bars) || (b.beats - a.beats) || compareId(a, b));
}

function topByBars(tracks, limit) {
  if (limit < 0) {
    return [];
  }
  return orderTracks(tracks, "bars").slice(0, limit);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const size = ordered.length;
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function barSpan(tracks) {
  let span = 0;
  for (const track of tracks) {
    span += track.bars;
  }
  return span;
}

module.exports = { ORDERS, orderTracks, topByBars, medianOf, barSpan };
