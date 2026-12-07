"use strict";

function matches(runner, args) {
  if (args.class !== undefined && runner.archetype !== args.class) {
    return false;
  }
  if (args.status !== undefined && runner.status !== args.status) {
    return false;
  }
  if (args.min_dist !== undefined && runner.distance < args.min_dist) {
    return false;
  }
  if (args.min_score !== undefined && runner.score < args.min_score) {
    return false;
  }
  return true;
}

function compareIds(left, right) {
  if (left === right) {
    return 0;
  }
  return left < right ? -1 : 1;
}

function rankCompare(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.distance !== right.distance) {
    return right.distance - left.distance;
  }
  if (left.kills !== right.kills) {
    return right.kills - left.kills;
  }
  return compareIds(left.rid, right.rid);
}

function filterCompare(left, right) {
  if (left.distance !== right.distance) {
    return right.distance - left.distance;
  }
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  return compareIds(left.rid, right.rid);
}

function filterRunners(runners, args) {
  let hits = runners.filter((runner) => matches(runner, args));
  hits.sort(filterCompare);
  if (args.top !== undefined) {
    hits = hits.slice(0, args.top);
  }
  return hits;
}

function leaderboard(runners, top) {
  const ordered = runners.slice();
  ordered.sort(rankCompare);
  return ordered.slice(0, top);
}

module.exports = { matches, compareIds, rankCompare, filterCompare, filterRunners, leaderboard };
