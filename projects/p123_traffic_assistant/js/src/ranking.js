"use strict";

const { exactArgs, parseInteger } = require("./parser");
const { sortedRoads } = require("./store");

function congestionScore(road) {
  return road.flow * 2 + road.accident * 500 + (10000 - road.quality);
}

function rankedRoads(state) {
  const rows = sortedRoads(state);
  rows.sort((left, right) => {
    const difference = congestionScore(right) - congestionScore(left);
    if (difference !== 0) {
      return difference;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  return rows;
}

function commandTop(state, args) {
  if (!exactArgs(args, 1)) {
    return ["ERR ARGS"];
  }
  const limit = parseInteger(args[0]);
  if (limit === null) {
    return ["ERR NUM"];
  }
  if (limit < 1 || limit > 50) {
    return ["ERR RANGE"];
  }
  const output = [];
  const rows = rankedRoads(state);
  for (let index = 0; index < rows.length && index < limit; index += 1) {
    const road = rows[index];
    output.push("RANK " + String(index + 1) + " " + road.id + " " +
      String(congestionScore(road)));
  }
  output.push("END");
  return output;
}

module.exports = { congestionScore, rankedRoads, commandTop };
