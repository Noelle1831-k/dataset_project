"use strict";

const { advise, statusOf } = require("./domain");

function evaluateMetrics() {
  function summarize(ranked, totalResources, budget) {
    const scores = ranked.map((entry) => entry.score);
    let total = 0;
    for (const score of scores) total += score;
    const count = scores.length;
    const mean = count > 0 ? Math.floor(total / count) : 0;
    const median = count > 0 ? scores[Math.floor((count - 1) / 2)] : 0;
    const maximum = count > 0 ? scores[0] : 0;
    const used = budget > 0 ? Math.floor(totalResources * 10000 / budget) : 0;
    return { count, mean, median, max: maximum, used };
  }

  function renderHeader(total, shown, summary) {
    return `LEADERBOARD total=${total} shown=${shown} mean=${summary.mean} median=${summary.median} max=${summary.max} used=${summary.used}`;
  }

  function renderRow(rank, entry, target) {
    const advice = advise(entry.player, target);
    return `RANK rank=${rank} id=${entry.player.ident} score=${entry.score} status=${statusOf(entry.player, target)} action=${advice.action}`;
  }

  function renderRows(ranked, target) {
    const lines = [];
    for (let index = 0; index < ranked.length; index += 1) {
      lines.push(renderRow(index + 1, ranked[index], target));
    }
    lines.push("END");
    return lines;
  }

  return { summarize, renderHeader, renderRow, renderRows };
}

module.exports = { evaluateMetrics };
