"use strict";

// Predicate filtering, multi-key sorting and top-K selection.
const { computeScore } = require("./domain");

function matchJob(job, bounds) {
  if (bounds.freq !== undefined && job.freq !== bounds.freq) return false;
  if (bounds.dest !== undefined && job.dest !== bounds.dest) return false;
  if (bounds.status !== undefined && job.status !== bounds.status) return false;
  if (bounds.min_size !== undefined && job.size < bounds.min_size) return false;
  if (bounds.max_size !== undefined && job.size > bounds.max_size) return false;
  return true;
}

function filterJobs(registry, bounds) {
  return registry.all().filter((job) => matchJob(job, bounds));
}

function rankKey(job) {
  return [-computeScore(job), -job.priority, job.id];
}

function compareRank(left, right) {
  const a = rankKey(left);
  const b = rankKey(right);
  for (let index = 0; index < a.length; index += 1) {
    if (a[index] < b[index]) return -1;
    if (a[index] > b[index]) return 1;
  }
  return 0;
}

function leaderboard(registry, top) {
  return registry.all().sort(compareRank).slice(0, top);
}

function sortBySize(registry) {
  return registry
    .all()
    .sort((left, right) => (left.size === right.size ? left.id.localeCompare(right.id) : right.size - left.size));
}

function countMatching(registry, bounds) {
  let total = 0;
  for (const job of registry.all()) {
    if (matchJob(job, bounds)) total += 1;
  }
  return total;
}

module.exports = {
  matchJob,
  filterJobs,
  rankKey,
  compareRank,
  leaderboard,
  sortBySize,
  countMatching,
};
