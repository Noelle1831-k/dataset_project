"use strict";

const { provinceScore } = require("./store");

function compareProvinces(left, right) {
  const scoreDelta = provinceScore(right) - provinceScore(left);
  if (scoreDelta !== 0) {
    return scoreDelta;
  }
  return left.pid - right.pid;
}

function rankedProvinces(state) {
  const copy = state.provinces.slice();
  copy.sort(compareProvinces);
  return copy;
}

function rankCommand(state, k) {
  if (state.n === 0) {
    return "ERR STATE";
  }
  if (k < 1) {
    return "ERR ARG";
  }
  const limit = k <= state.n ? k : state.n;
  const lines = [];
  const ordered = rankedProvinces(state);
  for (let index = 0; index < limit; index += 1) {
    const province = ordered[index];
    lines.push(`RANK ${province.pid} ${provinceScore(province)} ${province.owner}`);
  }
  return lines.length > 0 ? lines.join("\n") : "ERR ARG";
}

module.exports = { compareProvinces, rankedProvinces, rankCommand };
