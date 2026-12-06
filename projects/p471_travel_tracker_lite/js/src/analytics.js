"use strict";

// Integer-only aggregate report over the whole trip container.

const { countOf, statusCounts, durationOf, isFlagged } = require("./store");

function medianOf(values) {
  const size = values.length;
  if (size === 0) {
    return 0;
  }
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return values[mid];
  }
  return Math.floor((values[mid - 1] + values[mid]) / 2);
}

function outlierCount(store, median) {
  let total = 0;
  for (let i = 0; i < store.trips.length; i += 1) {
    const budget = store.trips[i].budget;
    if (budget > 0 && budget > 2 * median) {
      total += 1;
    }
  }
  return total;
}

function favoriteActivity(store) {
  const tally = {};
  for (let i = 0; i < store.trips.length; i += 1) {
    const acts = store.trips[i].acts;
    for (let j = 0; j < acts.length; j += 1) {
      const name = acts[j];
      if (tally[name] === undefined) {
        tally[name] = 1;
      } else {
        tally[name] += 1;
      }
    }
  }
  let bestName = "-";
  let bestCount = 0;
  const names = Object.keys(tally).sort();
  for (let i = 0; i < names.length; i += 1) {
    const count = tally[names[i]];
    if (count > bestCount) {
      bestCount = count;
      bestName = names[i];
    }
  }
  return [bestName, bestCount];
}

function buildStats(store) {
  const total = countOf(store);
  const tally = statusCounts(store);
  const budgets = store.trips.map((trip) => trip.budget).sort((a, b) => a - b);
  let budgetSum = 0;
  for (let i = 0; i < budgets.length; i += 1) {
    budgetSum += budgets[i];
  }
  const median = medianOf(budgets);
  let scoreSum = 0;
  let maxScore = 0;
  for (let i = 0; i < store.trips.length; i += 1) {
    const score = store.trips[i].score;
    scoreSum += score;
    if (score > maxScore) {
      maxScore = score;
    }
  }
  let avgBudget = 0;
  let avgScore = 0;
  if (total > 0) {
    avgBudget = Math.floor(budgetSum / total);
    avgScore = Math.floor(scoreSum / total);
  }
  let duration = 0;
  let flagged = 0;
  for (let i = 0; i < store.trips.length; i += 1) {
    duration += durationOf(store.trips[i]);
    if (isFlagged(store.trips[i])) {
      flagged += 1;
    }
  }
  const fav = favoriteActivity(store);
  return [
    "TOTAL " + total,
    "PAST " + tally.PAST,
    "FUTURE " + tally.FUTURE,
    "ACTIVE " + tally.ACTIVE,
    "BUDGET " + budgetSum,
    "AVGBUDGET " + avgBudget,
    "MEDIANBUDGET " + median,
    "MAXSCORE " + maxScore,
    "AVGSCORE " + avgScore,
    "DURATION " + duration,
    "FLAGGED " + flagged,
    "OUTLIERS " + outlierCount(store, median),
    "FAVACT " + fav[0] + " " + fav[1],
  ];
}

module.exports = { medianOf, outlierCount, favoriteActivity, buildStats };
