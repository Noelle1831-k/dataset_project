"use strict";

function themeTally(store) {
  const counts = new Map();
  for (const game of store.games) {
    const theme = game.theme;
    if (counts.has(theme)) {
      counts.set(theme, counts.get(theme) + 1);
    } else {
      counts.set(theme, 1);
    }
  }
  return counts;
}

function dominantTheme(counts) {
  let best = "";
  let bestCount = 0;
  for (const theme of counts.keys()) {
    const count = counts.get(theme);
    if (count > bestCount || (count === bestCount && theme < best)) {
      best = theme;
      bestCount = count;
    }
  }
  if (bestCount === 0) {
    return "-";
  }
  return best;
}

function meanOf(values) {
  let total = 0;
  for (const value of values) {
    total += value;
  }
  if (values.length === 0) {
    return 0;
  }
  return Math.floor(total / values.length);
}

function cmdStats(store) {
  const games = store.games;
  const counts = themeTally(store);
  const ratings = [];
  const complexities = [];
  const durations = [];
  for (const game of games) {
    ratings.push(game.rating);
    complexities.push(game.cx);
    durations.push(game.dur);
  }
  const line =
    "STATS games=" +
    games.length +
    " adds=" +
    store.adds +
    " undos=" +
    store.undos +
    " themes=" +
    counts.size +
    " avg_rating=" +
    meanOf(ratings) +
    " avg_cx=" +
    meanOf(complexities) +
    " avg_dur=" +
    meanOf(durations) +
    " top=" +
    dominantTheme(counts);
  return [line];
}

module.exports = {
  themeTally,
  dominantTheme,
  meanOf,
  cmdStats,
};
