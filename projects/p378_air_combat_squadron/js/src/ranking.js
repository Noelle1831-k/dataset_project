"use strict";

const { parseInteger } = require("./parser");

const DEFAULT_K = 3;
const MAX_K = 50;

function rankComparator(a, b) {
  const powerDelta = b.power() - a.power();
  if (powerDelta !== 0) {
    return powerDelta;
  }
  if (a.speed !== b.speed) {
    return b.speed - a.speed;
  }
  if (a.pid < b.pid) {
    return -1;
  } else if (a.pid > b.pid) {
    return 1;
  }
  return 0;
}

function orderedPlanes(sq) {
  const arr = [];
  for (const plane of sq.planes) {
    arr.push(plane);
  }
  arr.sort(rankComparator);
  return arr;
}

function topK(sq, k) {
  const arr = orderedPlanes(sq);
  if (k >= arr.length) {
    return arr;
  }
  return arr.slice(0, k);
}

function cmdRank(sq, args) {
  if (!sq.active) {
    return "ERR NO_INIT";
  }
  let k = DEFAULT_K;
  if (args.length === 2) {
    k = parseInteger(args[1], 1, MAX_K);
    if (k === null) {
      return "ERR ARG";
    }
  } else if (args.length !== 1) {
    return "ERR ARG";
  }
  const chosen = topK(sq, k);
  const lines = ["OK RANK " + chosen.length];
  for (const plane of chosen) {
    lines.push(plane.pid + " " + plane.power());
  }
  return lines.join("\n");
}

module.exports = { cmdRank, orderedPlanes, topK, rankComparator };
