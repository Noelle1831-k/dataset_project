"use strict";

const { argumentCount, inRange, parseInts } = require("./parser");
const { MAX_NODE } = require("./store");

function rowKey(road) {
  return [road.congestion, road.accidents, road.distance, road.roadId];
}

function compareRows(left, right) {
  for (let i = 0; i < 4; i += 1) {
    if (left[i] !== right[i]) {
      return left[i] < right[i] ? -1 : 1;
    }
  }
  return 0;
}

function cmdList(store, args) {
  if (!argumentCount(args, 2)) {
    return "ERR ARGS";
  }
  const values = parseInts(args);
  if (values === null) {
    return "ERR ARGS";
  }
  if (!inRange(values[0], 1, MAX_NODE)) {
    return "ERR RANGE";
  }
  if (!inRange(values[1], 0, 10)) {
    return "ERR RANGE";
  }
  const matches = [];
  for (let i = 0; i < store.roads.length; i += 1) {
    const road = store.roads[i];
    if (road.active && road.src === values[0] && road.congestion <= values[1]) {
      matches.push(road);
    }
  }
  matches.sort((left, right) => compareRows(rowKey(left), rowKey(right)));
  const lines = ["LIST " + String(matches.length)];
  for (let i = 0; i < matches.length; i += 1) {
    const road = matches[i];
    lines.push(
      "ROAD " +
        String(road.roadId) +
        " " +
        String(road.dst) +
        " " +
        String(road.distance) +
        " " +
        String(road.speed) +
        " " +
        String(road.congestion) +
        " " +
        String(road.accidents)
    );
  }
  return lines.join("\n");
}

module.exports = { cmdList };
