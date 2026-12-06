"use strict";

const { parseIntStrict } = require("./parser");
const { score } = require("./ranking");

const PLAN_EPOCH = 2026;

function distinctYears(trips) {
  const years = trips.map((trip) => trip.year);
  years.sort((a, b) => a - b);
  let count = 0;
  let previous = null;
  for (const year of years) {
    if (previous === null || year !== previous) {
      count += 1;
      previous = year;
    }
  }
  return count;
}

function medianRating(trips) {
  if (trips.length === 0) {
    return 0;
  }
  const ratings = trips.map((trip) => trip.rating);
  ratings.sort((a, b) => a - b);
  const index = Math.floor((ratings.length - 1) / 2);
  return ratings[index];
}

function bestTrip(trips) {
  if (trips.length === 0) {
    return null;
  }
  let winner = trips[0];
  for (const trip of trips.slice(1)) {
    const tripScore = score(trip);
    const winnerScore = score(winner);
    if (tripScore > winnerScore) {
      winner = trip;
    } else if (tripScore === winnerScore && trip.id < winner.id) {
      winner = trip;
    }
  }
  return winner;
}

function renderStats(store) {
  const trips = store.all();
  let totalDays = 0;
  let totalCost = 0;
  let totalRating = 0;
  for (const trip of trips) {
    totalDays += trip.days;
    totalCost += trip.cost;
    totalRating += trip.rating;
  }
  let average = 0;
  if (trips.length > 0) {
    average = Math.floor(totalRating / trips.length);
  }
  const winner = bestTrip(trips);
  const bestId = winner === null ? "-" : winner.id;
  return `STATS trips=${trips.length} days=${totalDays} cost=${totalCost} avg=${average} ` +
    `median=${medianRating(trips)} years=${distinctYears(trips)} best=${bestId}`;
}

function cheaper(left, right) {
  if (left.cost !== right.cost) {
    return left.cost < right.cost;
  }
  return left.id < right.id;
}

function plannedTrips(trips) {
  const planned = trips.filter((trip) => trip.year >= PLAN_EPOCH);
  for (let i = 1; i < planned.length; i += 1) {
    const probe = planned[i];
    let j = i - 1;
    while (j >= 0 && cheaper(probe, planned[j])) {
      planned[j + 1] = planned[j];
      j -= 1;
    }
    planned[j + 1] = probe;
  }
  return planned;
}

function renderPlan(store, argv) {
  if (argv.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const budget = parseIntStrict(argv[0]);
  if (budget === null) {
    return ["ERR SYNTAX"];
  }
  if (budget < 0 || budget > 1000000000) {
    return ["ERR DOMAIN"];
  }
  let used = 0;
  const chosen = [];
  for (const trip of plannedTrips(store.all())) {
    if (used + trip.cost <= budget) {
      chosen.push(trip.id);
      used += trip.cost;
    }
  }
  const ids = chosen.length === 0 ? "-" : chosen.join(",");
  return [`PLAN count=${chosen.length} cost=${used} ids=${ids}`];
}

module.exports = {
  PLAN_EPOCH,
  distinctYears,
  medianRating,
  bestTrip,
  renderStats,
  cheaper,
  plannedTrips,
  renderPlan
};
