"use strict";

const { scoreOf } = require("./domain");

function compareTrips(left, right) {
  if (left.duration_min !== right.duration_min) {
    return left.duration_min - right.duration_min;
  }
  if (left.cost_cents !== right.cost_cents) {
    return left.cost_cents - right.cost_cents;
  }
  return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
}

function filterTrips(trips, criteria) {
  const selected = [];
  for (const trip of trips) {
    if (criteria.mode !== undefined && trip.mode !== criteria.mode) {
      continue;
    }
    if (criteria.origin !== undefined && trip.origin !== criteria.origin) {
      continue;
    }
    if (criteria.destination !== undefined
      && trip.destination !== criteria.destination) {
      continue;
    }
    if (criteria.max_duration !== undefined
      && trip.duration_min > criteria.max_duration) {
      continue;
    }
    if (criteria.max_cost !== undefined && trip.cost_cents > criteria.max_cost) {
      continue;
    }
    selected.push(trip);
  }
  selected.sort(compareTrips);
  return selected;
}

function planBest(trips, origin, destination, maxDuration, budget) {
  const candidates = [];
  for (const trip of trips) {
    if (trip.origin !== origin || trip.destination !== destination) {
      continue;
    }
    if (trip.duration_min > maxDuration || trip.cost_cents > budget) {
      continue;
    }
    candidates.push({ score: scoreOf(trip), id: trip.id, trip });
  }
  if (candidates.length === 0) {
    return null;
  }
  candidates.sort((left, right) => {
    if (left.score !== right.score) {
      return left.score - right.score;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  return { trip: candidates[0].trip, score: candidates[0].score };
}

module.exports = { filterTrips, planBest };
