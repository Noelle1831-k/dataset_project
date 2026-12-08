"use strict";
// Stable formatters shared by the operation and router layers.
function renderQuoteLines(batch, ranked) {
  const winner = ranked[0];
  const lines = ["BEST provider=" + winner.provider.ident + " fare=" + winner.fare];
  batch.forEach((quote, index) => {
    lines.push("RANK " + (index + 1) + " provider=" + quote.provider +
      " mode=" + quote.mode + " fare=" + quote.fare);
  });
  return lines;
}

function renderRollback(undone, remaining) {
  return "OK rolled_back=" + undone + " remaining=" + remaining;
}

function renderFilter(rows) {
  if (rows.length === 0) return ["EMPTY"];
  const lines = ["MATCH " + rows.length];
  rows.forEach((quote) => {
    lines.push("QUOTE route=" + quote.route + " provider=" + quote.provider +
      " mode=" + quote.mode + " fare=" + quote.fare);
  });
  return lines;
}

function renderLeaderboard(rows) {
  if (rows.length === 0) return ["EMPTY"];
  return rows.map((row, index) => "RANK " + (index + 1) +
    " provider=" + row.ident + " wins=" + row.wins);
}

function renderReport(stats, providerCount) {
  if (stats.count === 0) return ["EMPTY", "PROVIDERS " + providerCount];
  return [
    "COUNT " + stats.count,
    "MIN " + stats.min,
    "MAX " + stats.max,
    "MEAN " + stats.mean,
    "MEDIAN " + stats.median,
    "P90 " + stats.p90,
    "ROUTES " + stats.routes,
    "PROVIDERS " + providerCount,
  ];
}

module.exports = { renderQuoteLines, renderRollback, renderFilter, renderLeaderboard, renderReport };
