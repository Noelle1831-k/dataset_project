"use strict";

const domain = require("./domain");

function medianOf(values) {
  const n = values.length;
  if (n === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function p90Of(values) {
  const n = values.length;
  if (n === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  let index = Math.floor((n * 90 + 99) / 100) - 1;
  if (index < 0) {
    index = 0;
  }
  if (index >= n) {
    index = n - 1;
  }
  return ordered[index];
}

function summarize(reg) {
  const scores = reg.allMatches()
    .filter((match) => domain.isRecorded(match))
    .map((match) => domain.performanceScore(match));
  const total = scores.reduce((acc, value) => acc + value, 0);
  const mean = scores.length ? Math.floor(total / scores.length) : 0;
  let outliers = 0;
  for (const score of scores) {
    if (score > mean && score * 100 >= mean * 175) {
      outliers += 1;
    }
  }
  return {
    scores, total, mean,
    median: medianOf(scores), p90: p90Of(scores),
    max: scores.length ? Math.max(...scores) : 0,
    min: scores.length ? Math.min(...scores) : 0,
    outliers,
  };
}

function sportsRollup(reg) {
  const groups = {};
  for (const match of reg.allMatches()) {
    if (!groups[match.sport]) {
      groups[match.sport] = { count: 0, rec: 0, total: 0 };
    }
    const bucket = groups[match.sport];
    bucket.count += 1;
    if (domain.isRecorded(match)) {
      bucket.rec += 1;
      bucket.total += domain.performanceScore(match);
    }
  }
  const lines = [];
  for (const sport of Object.keys(groups).sort()) {
    const bucket = groups[sport];
    const mean = bucket.rec ? Math.floor(bucket.total / bucket.rec) : 0;
    lines.push("SPORT " + sport + " count=" + bucket.count +
      " recorded=" + bucket.rec + " mean=" + mean);
  }
  return lines;
}

function reportAll(reg) {
  const stats = summarize(reg);
  const lines = ["OK STATS count=" + reg.count() + " recorded=" + reg.recordedCount() +
    " pending=" + reg.pendingCount()];
  lines.push("TOTAL_SCORE " + stats.total);
  lines.push("MEAN " + stats.mean);
  lines.push("MEDIAN " + stats.median);
  lines.push("P90 " + stats.p90);
  lines.push("MAX " + stats.max);
  lines.push("MIN " + stats.min);
  lines.push("OUTLIERS " + stats.outliers);
  const sports = new Set(reg.allMatches().map((match) => match.sport));
  lines.push("SPORTS " + sports.size);
  lines.push(...sportsRollup(reg));
  return { ok: true, lines };
}

function reportMatch(reg, match) {
  const matchId = match.id;
  const score = domain.performanceScore(match);
  const lines = ["OK REPORT " + matchId,
    "SPORT " + match.sport,
    "TEAMS " + match.home + " vs " + match.away,
    "STATUS " + match.status,
    "METRICS goals=" + domain.renderMetric(match, "goals") +
      " assists=" + domain.renderMetric(match, "assists") +
      " minutes=" + domain.renderMetric(match, "minutes"),
    "SCORE " + score];
  if (!domain.isRecorded(match)) {
    lines.push("RANK -/" + reg.recordedCount());
    lines.push("PERCENTILE 0");
  } else {
    const peers = reg.allMatches()
      .filter((peer) => domain.isRecorded(peer))
      .map((peer) => domain.performanceScore(peer));
    const total = peers.length;
    let rank = 1;
    let lower = 0;
    for (const value of peers) {
      if (value > score) {
        rank += 1;
      }
      if (value < score) {
        lower += 1;
      }
    }
    const band = total > 1 ? Math.floor((10000 * lower) / (total - 1)) : 10000;
    lines.push("RANK " + rank + "/" + total);
    lines.push("PERCENTILE " + band);
  }
  lines.push("VERDICT " + domain.verdictFor(score, match.status));
  return { ok: true, lines };
}

module.exports = {
  medianOf, p90Of, summarize, sportsRollup, reportAll, reportMatch,
};
