"use strict";

const { parseInteger } = require("./parser");

const RANK_MIN = 1;
const RANK_MAX = 200;

function scoreOf(track) {
  const energy = Math.floor((track.gain * track.dur) / 10000);
  const tempo = track.bpm * 2;
  let pitch = track.pitch;
  if (pitch < 0) {
    pitch = -pitch;
  }
  return energy + tempo + pitch * 3;
}

function parseK(args) {
  if (args.length !== 1) {
    return [false, 0];
  }
  const k = parseInteger(args[0]);
  if (k === null) {
    return [false, 0];
  }
  if (k < RANK_MIN || k > RANK_MAX) {
    return [false, 0];
  }
  return [true, k];
}

function compare(left, right) {
  if (left[1] !== right[1]) {
    return left[1] > right[1] ? -1 : 1;
  }
  if (left[0] < right[0]) {
    return -1;
  }
  if (left[0] > right[0]) {
    return 1;
  }
  return 0;
}

function ordered(store) {
  const entries = [];
  const ids = store.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const track = store.get(ids[i]);
    if (track === null) {
      continue;
    }
    entries.push([track.id, scoreOf(track)]);
  }
  for (let i = 1; i < entries.length; i += 1) {
    const key = entries[i];
    let j = i - 1;
    while (j >= 0 && compare(entries[j], key) > 0) {
      entries[j + 1] = entries[j];
      j -= 1;
    }
    entries[j + 1] = key;
  }
  return entries;
}

function topK(store, k) {
  const entries = ordered(store);
  let limit = k;
  if (limit > entries.length) {
    limit = entries.length;
  }
  return entries.slice(0, limit);
}

function renderRank(entries) {
  const lines = ["RANK " + entries.length];
  for (let i = 0; i < entries.length; i += 1) {
    lines.push(entries[i][0] + " " + entries[i][1]);
  }
  return lines;
}

module.exports = { RANK_MIN, RANK_MAX, scoreOf, parseK, compare, ordered, topK, renderRank };
