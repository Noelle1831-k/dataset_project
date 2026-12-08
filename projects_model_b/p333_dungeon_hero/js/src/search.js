// Predicate scans, canonical multi-key ordering and top-K slicing.

const { SORTS } = require("./domain");

function byId(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function matching(heroes, className, status, minScore, maxHp) {
  const selected = heroes.filter((hero) => {
    if (className !== null && hero["class"] !== className) {
      return false;
    }
    if (status !== null && hero.status !== status) {
      return false;
    }
    if (minScore !== null && hero.score < minScore) {
      return false;
    }
    if (maxHp !== null && hero.hp > maxHp) {
      return false;
    }
    return true;
  });
  return selected.sort(byId);
}

function rankComparator(field) {
  const primary = SORTS.includes(field) ? field : "score";
  return (left, right) => {
    if (left[primary] !== right[primary]) {
      return right[primary] - left[primary];
    }
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return byId(left, right);
  };
}

function leaderboard(heroes, top, field) {
  const ordered = heroes.slice().sort(rankComparator(field));
  return ordered.slice(0, top);
}

module.exports = { leaderboard, matching };
