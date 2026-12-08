"use strict";
// Predicate filtering, multi-key ordering and top-K leaderboards.
const { comparePaths, pathLength } = require("./domain");

function headNum(path) {
  return path.tiles[0].num;
}

function inWindow(path, lo, hi, minLen) {
  const number = headNum(path);
  if (number < lo || number > hi) return false;
  return pathLength(path) >= minLen;
}

function selectWindow(paths, lo, hi, minLen) {
  const hits = paths.filter((path) => inWindow(path, lo, hi, minLen));
  hits.sort(comparePaths);
  return hits;
}

function topRanked(paths, k) {
  const ordered = paths.slice().sort(comparePaths);
  if (k >= ordered.length) return ordered;
  return ordered.slice(0, k);
}

function bestScore(paths) {
  let best = 0;
  for (const path of paths) {
    if (path.score > best) best = path.score;
  }
  return best;
}

module.exports = { headNum, inWindow, selectWindow, topRanked, bestScore };
