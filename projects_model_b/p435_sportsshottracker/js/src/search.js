"use strict";

const { LexError, checkKeys, decodeChoice, decodeInt, optional } = require("./lexer");
const { OUTCOMES, SHOT_TYPES } = require("./domain");

const FILTER_KEYS = ["type", "outcome", "min_dist", "max_dist"];
const METRICS = ["acc", "made", "volume"];
const DEFAULT_TOP = 3;

function parseFilters(args) {
  // Decode optional report predicates from already-known argument keys.
  checkKeys(args, FILTER_KEYS);
  const filters = { type: null, outcome: null, minDist: 0, maxDist: 9999 };
  const rawType = optional(args, "type");
  const rawOutcome = optional(args, "outcome");
  const rawLow = optional(args, "min_dist");
  const rawHigh = optional(args, "max_dist");
  if (rawType !== undefined) {
    filters.type = decodeChoice(rawType, SHOT_TYPES);
  }
  if (rawOutcome !== undefined) {
    filters.outcome = decodeChoice(rawOutcome, OUTCOMES);
  }
  if (rawLow !== undefined) {
    filters.minDist = decodeInt(rawLow, 0, 9999);
  }
  if (rawHigh !== undefined) {
    filters.maxDist = decodeInt(rawHigh, 0, 9999);
  }
  if (filters.minDist > filters.maxDist) {
    throw new LexError("RANGE");
  }
  return filters;
}

function matches(shot, filters) {
  // Evaluate every active predicate against one shot.
  if (filters.type !== null && shot.shotType !== filters.type) {
    return false;
  }
  if (filters.outcome !== null && shot.outcome !== filters.outcome) {
    return false;
  }
  if (shot.dist < filters.minDist || shot.dist > filters.maxDist) {
    return false;
  }
  return true;
}

function select(shots, filters) {
  // Return the filtered shot list in logging order.
  return shots.filter((shot) => matches(shot, filters));
}

function compareIds(left, right) {
  // ASCII identifier comparison, matching byte-wise string ordering.
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function sortByDistance(shots) {
  // Stable distance scan with shot-id as the secondary key.
  return shots.slice().sort((left, right) => {
    if (left.dist !== right.dist) {
      return left.dist - right.dist;
    }
    return left.shotId - right.shotId;
  });
}

function rankAthletes(entries, metric) {
  // Order leaderboard entries by metric with id-based tie-breaking.
  const ordered = entries.slice().sort((left, right) => {
    if (metric === "acc") {
      if (right.accBps !== left.accBps) {
        return right.accBps - left.accBps;
      }
      if (right.made !== left.made) {
        return right.made - left.made;
      }
    } else if (metric === "made") {
      if (right.made !== left.made) {
        return right.made - left.made;
      }
    } else if (right.attempts !== left.attempts) {
      return right.attempts - left.attempts;
    }
    return compareIds(left.athleteId, right.athleteId);
  });
  ordered.forEach((entry, index) => {
    entry.rank = index + 1;
  });
  return ordered;
}

module.exports = {
  FILTER_KEYS, METRICS, DEFAULT_TOP, parseFilters, matches, select,
  compareIds, sortByDistance, rankAthletes,
};
