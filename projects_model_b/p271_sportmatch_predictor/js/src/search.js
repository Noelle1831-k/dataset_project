"use strict";

/** Predicate filtering, multi-key ordering and top-K leaderboard selection. */

const { STATUS } = require("./domain");

function scoredMatches(registry) {
  /** Every fixture that already carries a prediction. */
  return registry.allMatches().filter((match) => match.status !== STATUS.PENDING);
}

function byProbability(a, b) {
  /** Probability descending, then match id ascending in byte order. */
  if (a.pHome !== b.pHome) {
    return b.pHome - a.pHome;
  }
  if (a.mid < b.mid) {
    return -1;
  }
  if (a.mid > b.mid) {
    return 1;
  }
  return 0;
}

function byScore(a, b) {
  /** Accuracy score descending, then match id ascending in byte order. */
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.mid < b.mid) {
    return -1;
  }
  if (a.mid > b.mid) {
    return 1;
  }
  return 0;
}

function filterMatches(registry, sport, minimumHome) {
  /** Sport predicate plus a home-probability floor, ordered deterministically. */
  const rows = [];
  for (const match of scoredMatches(registry)) {
    if (match.sport !== sport) {
      continue;
    }
    if (match.pHome < minimumHome) {
      continue;
    }
    rows.push(match);
  }
  rows.sort(byProbability);
  return rows;
}

function leaderboard(registry, limit) {
  /** Resolved fixtures ranked by accuracy score, capped at K. */
  const rows = registry.allMatches().filter((match) => match.status === STATUS.RESOLVED);
  rows.sort(byScore);
  return rows.slice(0, limit);
}

function bestResolved(registry) {
  /** Highest-scoring resolved fixture with the same tie-break, or null. */
  let best = null;
  for (const match of registry.allMatches()) {
    if (match.status !== STATUS.RESOLVED) {
      continue;
    }
    if (best === null || match.score > best.score) {
      best = match;
    } else if (match.score === best.score && match.mid < best.mid) {
      best = match;
    }
  }
  return best;
}

module.exports = { bestResolved, filterMatches, leaderboard, scoredMatches };
