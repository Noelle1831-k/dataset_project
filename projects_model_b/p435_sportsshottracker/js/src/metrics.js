"use strict";

const { ZONES, isMade, zoneIndex } = require("./domain");

const P90 = 90;

function lowerMedian(values) {
  // Lower median of an already sorted list, or 0 when empty.
  if (values.length === 0) {
    return 0;
  }
  return values[Math.floor((values.length - 1) / 2)];
}

function nearestRank(values, percent) {
  // Nearest-rank percentile of a sorted list, or 0 when empty.
  if (values.length === 0) {
    return 0;
  }
  const index = Math.floor(((values.length - 1) * percent) / 100);
  return values[index];
}

function hotZone(shots) {
  // Zone with the most made shots; ties break to the lowest band.
  const counts = [0, 0, 0, 0, 0];
  for (const shot of shots) {
    if (isMade(shot)) {
      counts[zoneIndex(shot.dist)] += 1;
    }
  }
  let best = 0;
  for (let index = 1; index < counts.length; index += 1) {
    if (counts[index] > counts[best]) {
      best = index;
    }
  }
  if (counts[best] === 0) {
    return "none";
  }
  return ZONES[best];
}

function summarize(shots) {
  // Aggregate attempts, makes, accuracy basis points and distance stats.
  let made = 0;
  let totalDist = 0;
  const distances = [];
  for (const shot of shots) {
    totalDist += shot.dist;
    distances.push(shot.dist);
    if (isMade(shot)) {
      made += 1;
    }
  }
  const attempts = shots.length;
  const missed = attempts - made;
  const accBps = attempts === 0 ? 0 : Math.floor((made * 10000) / attempts);
  const avg = attempts === 0 ? 0 : Math.floor(totalDist / attempts);
  distances.sort((left, right) => left - right);
  return {
    attempts,
    made,
    missed,
    accBps,
    avg,
    median: lowerMedian(distances),
    p90: nearestRank(distances, P90),
    hot: hotZone(shots),
  };
}

function formatReport(athlete, stats, alert) {
  // Render the canonical one-line REPORT payload.
  return (
    "REPORT athlete=" + athlete.athleteId + " sport=" + athlete.sport +
    " attempts=" + stats.attempts + " made=" + stats.made +
    " missed=" + stats.missed + " acc_bps=" + stats.accBps +
    " avg=" + stats.avg + " median=" + stats.median +
    " p90=" + stats.p90 + " hot=" + stats.hot + " alert=" + alert
  );
}

function formatLeaderboard(metric, entries) {
  // Render a leaderboard header followed by deterministic rank lines.
  const lines = ["LEADERBOARD metric=" + metric + " entries=" + entries.length];
  for (const entry of entries) {
    lines.push(
      "RANK " + entry.rank + " id=" + entry.athleteId +
      " name=" + entry.name + " sport=" + entry.sport +
      " attempts=" + entry.attempts + " made=" + entry.made +
      " acc_bps=" + entry.accBps
    );
  }
  return lines;
}

function formatUpdate(payload) {
  // Render a successful UPDATE acknowledgement.
  return "OK UPDATE shot=" + payload.shot + " dist=" + payload.dist +
    " outcome=" + payload.outcome;
}

module.exports = {
  P90, lowerMedian, nearestRank, hotZone, summarize,
  formatReport, formatLeaderboard, formatUpdate,
};
