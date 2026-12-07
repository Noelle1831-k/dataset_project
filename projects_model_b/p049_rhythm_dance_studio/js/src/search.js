'use strict';
// Predicate filtering, range scans and canonical multi-key ordering.
function rankKey(item) {
  return { score: item.score(), enrolled: item.enrolled, cid: item.cid };
}

function compareRank(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.enrolled !== right.enrolled) {
    return right.enrolled - left.enrolled;
  }
  if (left.cid < right.cid) {
    return -1;
  }
  if (left.cid > right.cid) {
    return 1;
  }
  return 0;
}

function matches(item, style, minLevel, maxFee) {
  if (style !== "*" && item.style !== style) {
    return false;
  }
  if (item.level < minLevel) {
    return false;
  }
  return item.fee <= maxFee;
}

function filterClasses(items, style, minLevel, maxFee) {
  const hits = items.filter((item) => matches(item, style, minLevel, maxFee));
  hits.sort((left, right) => compareRank(rankKey(left), rankKey(right)));
  return hits;
}

function leaderboard(items, top) {
  const ranked = items.slice();
  ranked.sort((left, right) => compareRank(rankKey(left), rankKey(right)));
  return ranked.slice(0, top);
}

module.exports = { rankKey, compareRank, matches, filterClasses, leaderboard };
