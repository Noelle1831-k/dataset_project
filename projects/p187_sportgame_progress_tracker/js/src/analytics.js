"use strict";

const parser = require("./parser");
const query = require("./query");

const ELITE_SCORE = 800;

function safeDen(value) {
  return value > 0 ? value : 1;
}

function meanOf(total, n) {
  if (n <= 0) {
    return 0;
  }
  return Math.floor(total / n);
}

function medianOf(scores, n) {
  if (n <= 0) {
    return 0;
  }
  if (n % 2 === 1) {
    return scores[(n - 1) / 2];
  }
  const left = scores[n / 2 - 1];
  const right = scores[n / 2];
  return Math.floor((left + right) / 2);
}

function summarize(entries) {
  const n = entries.length;
  let totalMin = 0;
  let totalScore = 0;
  let best = 0;
  let elite = 0;
  const scores = [];
  for (const entry of entries) {
    totalMin += entry.minutes;
    totalScore += entry.score;
    scores.push(entry.score);
    if (entry.score > best) {
      best = entry.score;
    }
    if (entry.score >= ELITE_SCORE) {
      elite += 1;
    }
  }
  scores.sort((a, b) => a - b);
  return {
    n,
    minTotal: totalMin,
    scoreTotal: totalScore,
    meanScore: meanOf(totalScore, n),
    medianScore: medianOf(scores, n),
    bestScore: best,
    elite,
    eff: Math.floor((totalScore * 1000) / safeDen(totalMin)),
  };
}

function statsCommand(tracker, tokens) {
  const sport = parser.parseWord(tokens[1], "ERR SPORT", 12, false);
  const agg = summarize(query.filterBySport(tracker, sport));
  return "STATS " + sport + " n=" + agg.n +
    " min_total=" + agg.minTotal +
    " score_total=" + agg.scoreTotal +
    " mean_score=" + agg.meanScore +
    " median_score=" + agg.medianScore +
    " best_score=" + agg.bestScore +
    " elite=" + agg.elite +
    " eff=" + agg.eff;
}

module.exports = { safeDen, meanOf, medianOf, summarize, statsCommand };
