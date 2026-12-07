"use strict";

// Predicate scans, multi-key ordering and top-K leaderboard selection.

function matches(record, criteria) {
  if (criteria.category !== undefined && record.category !== criteria.category) {
    return false;
  }
  if (criteria.term !== undefined && !record.title.toLowerCase().includes(criteria.term)) {
    return false;
  }
  if (criteria.min_rating !== undefined && record.rating < criteria.min_rating) {
    return false;
  }
  if (criteria.max_rating !== undefined && record.rating > criteria.max_rating) {
    return false;
  }
  if (criteria.min_minutes !== undefined && record.minutes < criteria.min_minutes) {
    return false;
  }
  if (criteria.max_minutes !== undefined && record.minutes > criteria.max_minutes) {
    return false;
  }
  return true;
}

function compareRecords(left, right) {
  if (left.rating !== right.rating) {
    return right.rating - left.rating;
  }
  if (left.minutes !== right.minutes) {
    return left.minutes - right.minutes;
  }
  if (left.sid === right.sid) {
    return 0;
  }
  return left.sid < right.sid ? -1 : 1;
}

function filterRecords(records, criteria) {
  const kept = records.filter((record) => matches(record, criteria));
  kept.sort(compareRecords);
  return kept;
}

function leaderboard(records, limit) {
  const ordered = records.slice().sort(compareRecords);
  return ordered.slice(0, limit);
}

module.exports = { matches, compareRecords, filterRecords, leaderboard };
