"use strict";

const { parseId, protocolError, requireKeys } = require("./lexer");

function evaluateMetrics(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  if (ordered.length === 0) {
    return { mean: 0, median: 0, p90: 0, outliers: 0 };
  }
  const total = ordered.reduce((sum, value) => sum + value, 0);
  const mean = Math.floor(total / ordered.length);
  let median = 0;
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    median = ordered[middle];
  } else {
    median = Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
  }
  const rank = Math.floor((9 * ordered.length + 9) / 10) - 1;
  const p90 = ordered[Math.max(0, Math.min(rank, ordered.length - 1))];
  const outliers = ordered.filter((value) => value > 2 * mean).length;
  return { median, mean, p90, outliers };
}

function renderSummary(stats) {
  return `mean=${stats.mean} median=${stats.median} p90=${stats.p90} outliers=${stats.outliers}`;
}

function createMetricsCalculator(repository, journal) {
  return {
    compute(values) {
      return evaluateMetrics(values);
    },
    report(args) {
      requireKeys(args, [], ["id"]);
      if ("id" in args) {
        const hunterId = parseId(args.id);
        const hunter = repository.getHunter(hunterId);
        if (hunter === undefined) {
          throw protocolError("NO_HUNTER");
        }
        const stats = evaluateMetrics(journal.scoreGains(hunterId));
        return [
          `REPORT ${hunterId} OK weapon=${hunter.weapon} armor=${hunter.armor} rank=${hunter.rank} hunts=${hunter.hunts} score=${hunter.score} coins=${hunter.coins} ${renderSummary(stats)}`,
        ];
      }
      const stats = evaluateMetrics(journal.scoreGains());
      return [
        `REPORT hunters=${repository.hunterCount()} hunts_total=${repository.totalHunts()} score_total=${repository.totalScore()} ${renderSummary(stats)}`,
      ];
    },
  };
}

module.exports = { evaluateMetrics, renderSummary, createMetricsCalculator };
