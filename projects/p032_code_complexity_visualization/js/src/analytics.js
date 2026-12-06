"use strict";

const ranking = require("./ranking");
const store = require("./store");

function recommendation(state, item) {
  const depth = store.depthOf(state, item.id);
  if (depth >= 4) {
    return "DEEP";
  }
  if (item.cc >= 15) {
    return "BRANCH";
  }
  if (item.dup >= 3000) {
    return "DUPLICATE";
  }
  return "SCORE";
}

function stats(state, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const items = Object.keys(state.items).map((key) => state.items[key]);
  let totalLoc = 0;
  let totalCc = 0;
  let totalScore = 0;
  let totalDup = 0;
  let maxDepth = 0;
  let high = 0;
  for (const item of items) {
    totalLoc += item.loc;
    totalCc += item.cc;
    totalScore += ranking.score(state, item);
    totalDup += item.dup;
    const depth = store.depthOf(state, item.id);
    if (depth > maxDepth) {
      maxDepth = depth;
    }
    if (ranking.risk(state, item) === "HIGH") {
      high += 1;
    }
  }
  const count = items.length;
  const avgScore = count ? Math.floor(totalScore / count) : 0;
  const avgDup = count ? Math.floor(totalDup / count) : 0;
  const lines = ["STATS " + count + " " + totalLoc + " " + totalCc + " " +
    avgScore + " " + maxDepth + " " + high + " " + avgDup];
  const unsafe = items.filter((item) => ranking.risk(state, item) === "HIGH");
  unsafe.sort((left, right) => {
    const difference = ranking.score(state, right) - ranking.score(state, left);
    return difference !== 0 ? difference : left.id - right.id;
  });
  for (const item of unsafe.slice(0, 3)) {
    lines.push("REC " + item.id + " " + recommendation(state, item));
  }
  lines.push("END");
  return lines;
}

module.exports = { recommendation, stats };
