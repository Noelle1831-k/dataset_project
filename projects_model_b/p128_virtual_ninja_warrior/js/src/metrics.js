'use strict';

function percentile90(sortedScores) {
  if (sortedScores.length === 0) {
    return 0;
  }
  const lastIndex = sortedScores.length - 1;
  const rawIndex = Math.floor((9 * sortedScores.length + 9) / 10) - 1;
  const index = Math.max(0, Math.min(rawIndex, lastIndex));
  return sortedScores[index];
}

function computeStatistics(registry) {
  const ninjas = registry.all();
  const count = ninjas.length;
  const vitality = registry.counts();
  const totalScore = ninjas.reduce((sum, ninja) => sum + ninja.score, 0);
  const totalMissions = ninjas.reduce((sum, ninja) => sum + ninja.missions, 0);
  const scores = ninjas.map((ninja) => ninja.score).sort((left, right) => left - right);

  if (count === 0) {
    return {
      count: 0,
      active: 0,
      down: 0,
      totalScore: 0,
      averageScore: 0,
      medianScore: 0,
      p90: 0,
      maxScore: 0,
      totalMissions: 0,
      outliers: 0,
    };
  }

  const averageScore = Math.floor(totalScore / count);
  const medianScore = scores[Math.floor((count - 1) / 2)];
  const p90 = percentile90(scores);
  const maxScore = scores[count - 1];
  let outliers = 0;
  if (averageScore > 0) {
    const doubledAverage = averageScore * 2;
    for (const score of scores) {
      if (score > doubledAverage) {
        outliers += 1;
      }
    }
  }

  return {
    count,
    active: vitality.active,
    down: vitality.down,
    totalScore,
    averageScore,
    medianScore,
    p90,
    maxScore,
    totalMissions,
    outliers,
  };
}

/**
 * Produce the canonical one-line report from a registry snapshot.
 */
function evaluateMetrics(registry) {
  const stats = computeStatistics(registry);
  const line =
    `OK REPORT count=${stats.count} active=${stats.active} down=${stats.down} ` +
    `total_score=${stats.totalScore} avg_score=${stats.averageScore} ` +
    `median_score=${stats.medianScore} p90=${stats.p90} ` +
    `max_score=${stats.maxScore} total_missions=${stats.totalMissions} ` +
    `outliers=${stats.outliers}`;
  return { ok: true, lines: [line], stats };
}

module.exports = { evaluateMetrics, computeStatistics, percentile90 };
