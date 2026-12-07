"use strict";
function rateValues(items) {
  return items.map((item) => item.rate).sort((a, b) => a - b);
}
function percentile(items, numerator, denominator) {
  const rates = rateValues(items);
  if (rates.length === 0 || denominator <= 0) return 0;
  const index = Math.floor(((rates.length - 1) * numerator) / denominator);
  return rates[index];
}
function evaluateMetrics(items) {
  const count = items.length;
  let games = 0;
  let wins = 0;
  for (const item of items) {
    games += item.games;
    wins += item.wins;
  }
  const rates = rateValues(items);
  const sum = rates.reduce((acc, value) => acc + value, 0);
  const avg = Math.floor(sum / count);
  const median = rates[Math.floor((count - 1) / 2)];
  return { count, games, wins, avg, median, best: rates[count - 1], worst: rates[0] };
}
function reportLine(items) {
  const m = evaluateMetrics(items);
  return `OK REPORT count=${m.count} games=${m.games} wins=${m.wins} avg=${m.avg} median=${m.median} best=${m.best} worst=${m.worst}`;
}
module.exports = { rateValues, percentile, evaluateMetrics, reportLine };
