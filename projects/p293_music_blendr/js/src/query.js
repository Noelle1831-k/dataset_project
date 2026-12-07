"use strict";

const { inRange, parseInteger } = require("./parser");

const LIST_LO_MIN = 0;
const LIST_HI_MAX = 1000;

function parseRange(args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX", [0, 0]];
  }
  const lo = parseInteger(args[0]);
  const hi = parseInteger(args[1]);
  if (!inRange(lo, LIST_LO_MIN, LIST_HI_MAX)) {
    return ["ERR RANGE", [0, 0]];
  }
  if (!inRange(hi, LIST_LO_MIN, LIST_HI_MAX)) {
    return ["ERR RANGE", [0, 0]];
  }
  if (lo > hi) {
    return ["ERR RANGE", [0, 0]];
  }
  return [null, [lo, hi]];
}

function matches(track, lo, hi) {
  return track.bpm >= lo && track.bpm <= hi;
}

function scan(store, lo, hi) {
  const selected = [];
  const ids = store.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const track = store.get(ids[i]);
    if (track === null) {
      continue;
    }
    if (!matches(track, lo, hi)) {
      continue;
    }
    selected.push(track);
  }
  return selected;
}

function renderList(tracks) {
  const lines = ["LIST " + tracks.length];
  for (let i = 0; i < tracks.length; i += 1) {
    const track = tracks[i];
    lines.push(track.id + " " + track.bpm + " " + track.pitch + " " +
      track.gain + " " + track.dur);
  }
  return lines;
}

module.exports = { LIST_LO_MIN, LIST_HI_MAX, parseRange, matches, scan, renderList };
