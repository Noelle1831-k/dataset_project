"use strict";

const parser = require("./parser");
const storeLib = require("./store");
const ranking = require("./ranking");

function matches(item, low, high, minSat) {
  if (item.hue < low || item.hue > high) {
    return false;
  }
  if (item.sat < minSat) {
    return false;
  }
  return true;
}

function runQuery(store, low, high, minSat) {
  const lines = [];
  const ordered = [];
  const keys = storeLib.sortedIds(store);
  for (let i = 0; i < keys.length; i += 1) {
    const item = store.items[keys[i]];
    if (matches(item, low, high, minSat)) {
      ordered.push(item);
    }
  }
  lines.push("RESULT " + ordered.length);
  for (let i = 0; i < ordered.length; i += 1) {
    const item = ordered[i];
    lines.push("ITEM " + item.id + " " + item.hue + " " + item.sat + " " +
      item.bri + " " + ranking.scoreOf(item) + " " + item.name);
  }
  return lines;
}

function validateRange(low, high, minSat) {
  if (!parser.inRange(low, 0, 359) || !parser.inRange(high, 0, 359)) {
    return null;
  }
  if (low > high) {
    return null;
  }
  if (!parser.inRange(minSat, 0, 1000)) {
    return null;
  }
  return [low, high, minSat];
}

module.exports = { matches, runQuery, validateRange };
