"use strict";

const domain = require("./domain");

function scoreValues(heroes) {
  // Extract the integer score vector.
  return heroes.map((hero) => hero.score);
}

function meanOf(vals) {
  // Integer floor mean; empty vector yields zero.
  if (vals.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < vals.length; i += 1) {
    total += vals[i];
  }
  return Math.floor(total / vals.length);
}

function medianOf(vals) {
  // Lower-middle median for even counts, no float ties.
  if (vals.length === 0) {
    return 0;
  }
  const ordered = vals.slice().sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function p90Of(vals) {
  // Nearest-rank 90th percentile with pure integer arithmetic.
  if (vals.length === 0) {
    return 0;
  }
  const ordered = vals.slice().sort((a, b) => a - b);
  let rank = Math.floor((9 * ordered.length + 9) / 10);
  rank = rank < 1 ? 1 : rank;
  rank = rank > ordered.length ? ordered.length : rank;
  return ordered[rank - 1];
}

function outlierCount(vals) {
  // Values strictly above twice the floor mean.
  if (vals.length === 0) {
    return 0;
  }
  const threshold = meanOf(vals) * 2;
  let count = 0;
  for (let i = 0; i < vals.length; i += 1) {
    if (vals[i] > threshold) {
      count += 1;
    }
  }
  return count;
}

function renderState(registry, seq) {
  // REPORT mode=state: header plus one HERO row per adventurer.
  const lines = ["OK REPORT mode=state heroes=" + registry.count()
    + " depth_max=" + registry.state.depth + " seq=" + seq];
  registry.all().forEach((hero) => {
    lines.push(domain.heroLine(hero));
  });
  return { ok: true, lines };
}

function renderCount(registry, seq) {
  // REPORT mode=count: aggregate counters only.
  return {
    ok: true,
    lines: ["OK REPORT mode=count heroes=" + registry.count()
      + " total_gold=" + registry.totalGold() + " depth_max="
      + registry.state.depth + " seq=" + seq],
  };
}

function renderStats(registry) {
  // REPORT mode=stats: distribution summary of hero scores.
  const vals = scoreValues(registry.all());
  let peak = 0;
  if (vals.length > 0) {
    peak = Math.max.apply(null, vals);
  }
  return {
    ok: true,
    lines: ["OK REPORT mode=stats n=" + vals.length
      + " mean=" + meanOf(vals) + " median=" + medianOf(vals)
      + " p90=" + p90Of(vals) + " max=" + peak
      + " outliers=" + outlierCount(vals)],
  };
}

module.exports = {
  scoreValues,
  meanOf,
  medianOf,
  p90Of,
  outlierCount,
  renderState,
  renderCount,
  renderStats,
};
