"use strict";

const domain = require("./domain");

function renderScene(prefix, scene) {
  return `${prefix} id=${scene.ident} start=${scene.start} end=${scene.end} dur=${scene.duration} score=${scene.score} label=${scene.label}`;
}

function percentile90(scores) {
  if (scores.length === 0) {
    return 0;
  }
  const index = (scores.length * 9 + 9) / 10 - 1;
  return scores[Math.floor(index)];
}

function medianScore(scores) {
  const count = scores.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return scores[middle];
  }
  return Math.floor((scores[middle - 1] + scores[middle]) / 2);
}

function countOutliers(scores, mean) {
  let total = 0;
  for (const score of scores) {
    const distance = score >= mean ? score - mean : mean - score;
    if (distance >= domain.OUTLIER_DISTANCE) {
      total += 1;
    }
  }
  return total;
}

function createMetricsCalculator(scenes) {
  const values = scenes.slice();

  function summarize() {
    const scores = values.map((scene) => scene.score).sort((left, right) => left - right);
    let duration = 0;
    let totalScore = 0;
    for (const scene of values) {
      duration += scene.duration;
      totalScore += scene.score;
    }
    const count = scores.length;
    const mean = count === 0 ? 0 : Math.floor(totalScore / count);
    return {
      count,
      total_duration: duration,
      mean_score: mean,
      median_score: medianScore(scores),
      p90_score: percentile90(scores),
      outliers: countOutliers(scores, mean),
    };
  }

  return { summarize };
}

function renderReport(stats) {
  return `REPORT count=${stats.count} total_duration=${stats.total_duration} mean_score=${stats.mean_score} median_score=${stats.median_score} p90_score=${stats.p90_score} outliers=${stats.outliers}`;
}

module.exports = { renderScene, percentile90, medianScore, countOutliers, createMetricsCalculator, renderReport };
