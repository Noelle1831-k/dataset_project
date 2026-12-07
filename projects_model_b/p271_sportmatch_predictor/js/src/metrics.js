"use strict";

/** Statistical rollups and the canonical stdout line formatters. */

const { BASIS, STATUS } = require("./domain");
const { bestResolved, scoredMatches } = require("./search");

function meanOf(values) {
  /** Non-negative integer floor mean; zero for an empty sequence. */
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < values.length; i += 1) {
    total += values[i];
  }
  return Math.floor(total / values.length);
}

function medianOf(values) {
  /** Lower-middle average for even counts using integer division. */
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(values) {
  /** Nearest-rank 90th percentile with the index clamped into range. */
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  let index = Math.floor((ordered.length * 90) / 100);
  if (index >= ordered.length) {
    index = ordered.length - 1;
  }
  return ordered[index];
}

function formatPrediction(match) {
  /** One-line PREDICT success record. */
  return "PREDICT " + match.mid + " HOME=" + match.pHome + " DRAW=" + match.pDraw
    + " AWAY=" + match.pAway + " PICK=" + match.pick + " CONF=" + match.confidence;
}

function formatResult(match) {
  /** One-line RESULT success record. */
  return "RESULT " + match.mid + " OUTCOME=" + match.outcome + " SCORE=" + match.score
    + " HIT=" + match.hit;
}

function formatReport(match) {
  /** Five-line reasoning breakdown for one fixture. */
  const lines = ["REPORT " + match.mid,
    "SPORT=" + match.sport + " HOME=" + match.home + " AWAY=" + match.away + " STATUS=" + match.status,
    "FORM_HOME=" + match.formHome + " FORM_AWAY=" + match.formAway
      + " ADVANTAGE=" + match.advantage + " H2H=" + match.h2h];
  if (match.status === STATUS.PENDING) {
    lines.push("PROB PENDING");
    lines.push("PICK=NONE CONF=0");
  } else {
    lines.push("PROB HOME=" + match.pHome + " DRAW=" + match.pDraw + " AWAY=" + match.pAway);
    lines.push("PICK=" + match.pick + " CONF=" + match.confidence);
  }
  return lines;
}

function evaluateMetrics(registry) {
  /** Four-line aggregate block over the whole registry. */
  const counts = registry.counts();
  const scored = scoredMatches(registry);
  const probabilities = scored.map((match) => match.pHome);
  const resolved = registry.allMatches().filter((match) => match.status === STATUS.RESOLVED);
  let hits = 0;
  for (const match of resolved) {
    hits += match.hit;
  }
  const scores = resolved.map((match) => match.score);
  const hitRate = resolved.length === 0 ? 0 : Math.floor((hits * BASIS) / resolved.length);
  const best = bestResolved(registry);
  return [
    "STATS MATCHES=" + registry.count() + " PENDING=" + counts.PENDING
      + " PREDICTED=" + counts.PREDICTED + " RESOLVED=" + counts.RESOLVED,
    "MEAN_HOME=" + meanOf(probabilities) + " MEDIAN_HOME=" + medianOf(probabilities)
      + " P90_HOME=" + percentile90(probabilities),
    "HITS=" + hits + " HIT_RATE=" + hitRate + " MEAN_SCORE=" + meanOf(scores),
    "BEST=" + (best === null ? "NONE" : best.mid),
  ];
}

module.exports = {
  evaluateMetrics,
  formatPrediction,
  formatReport,
  formatResult,
  meanOf,
  medianOf,
  percentile90,
};
