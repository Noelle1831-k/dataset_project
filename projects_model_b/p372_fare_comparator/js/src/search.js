"use strict";
// Predicate scans, rank aggregation and integer statistics.
function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function filterQuotes(quotes, mode, maximum) {
  const rows = quotes.filter((quote) => quote.mode === mode && quote.fare <= maximum);
  rows.sort((left, right) => {
    if (left.fare !== right.fare) return left.fare - right.fare;
    return compareIds(left.provider, right.provider) || compareIds(left.route, right.route);
  });
  return rows;
}

function leaderboard(quotes, limit) {
  const wins = new Map();
  for (const quote of quotes) {
    if (quote.best) wins.set(quote.provider, (wins.get(quote.provider) || 0) + 1);
  }
  const rows = Array.from(wins.entries());
  rows.sort((left, right) => {
    if (left[1] !== right[1]) return right[1] - left[1];
    return compareIds(left[0], right[0]);
  });
  return rows.slice(0, limit).map(([ident, count]) => ({ ident, wins: count }));
}

function statistics(quotes) {
  const values = quotes.map((quote) => quote.fare).sort((a, b) => a - b);
  const count = values.length;
  if (count === 0) {
    return { count: 0, min: 0, max: 0, mean: 0, median: 0, p90: 0, routes: 0 };
  }
  let total = 0;
  for (const value of values) total += value;
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? values[middle]
    : Math.floor((values[middle - 1] + values[middle]) / 2);
  const p90 = values[Math.floor(((count - 1) * 90) / 100)];
  const routes = new Set(quotes.map((quote) => quote.route)).size;
  return { count, min: values[0], max: values[count - 1],
    mean: Math.floor(total / count), median, p90, routes };
}

module.exports = { filterQuotes, leaderboard, statistics };
