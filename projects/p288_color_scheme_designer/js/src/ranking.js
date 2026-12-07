"use strict";

const parser = require("./parser");

const ERR_RANGE = "ERR RANGE";
const HUE_ANCHOR = 210;

function colorDistance(hue) {
  let delta = hue - HUE_ANCHOR;
  if (delta < 0) {
    delta = -delta;
  }
  if (delta > 180) {
    delta = 360 - delta;
  }
  return delta;
}

function scoreOf(item) {
  const huePart = (180 - colorDistance(item.hue)) * 20;
  const satPart = 1000 - Math.abs(item.sat - 650);
  const briPart = 1000 - Math.abs(item.bri - 550);
  const total = huePart + satPart + briPart;
  if (total < 0) {
    return 0;
  }
  return total;
}

function rankItems(store, limit) {
  const pool = [];
  const keys = Object.keys(store.items).sort();
  for (let i = 0; i < keys.length; i += 1) {
    const item = store.items[keys[i]];
    pool.push({ id: item.id, score: scoreOf(item), name: item.name });
  }
  pool.sort(function compare(left, right) {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  const trimmed = pool.slice(0, limit);
  const lines = ["RESULT " + trimmed.length];
  let position = 0;
  while (position < trimmed.length) {
    const row = trimmed[position];
    lines.push("RANK " + (position + 1) + " " + row.id + " " + row.score + " " + row.name);
    position += 1;
  }
  return lines;
}

function validateLimit(token) {
  const value = parser.parseIntStrict(token);
  if (!parser.inRange(value, 1, 100)) {
    return null;
  }
  return value;
}

module.exports = { scoreOf, colorDistance, rankItems, validateLimit };
