"use strict";

const { WEATHER_NAMES } = require("./mutations");

function integerMean(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (let index = 0; index < values.length; index += 1) {
    total += values[index];
  }
  return Math.floor(total / values.length);
}

function medianValue(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function topGenre(counts) {
  const keys = Object.keys(counts).sort();
  let best = "";
  let bestCount = 0;
  for (let index = 0; index < keys.length; index += 1) {
    const genre = keys[index];
    const current = counts[genre];
    if (current > bestCount || (current === bestCount && best === "")) {
      best = genre;
      bestCount = current;
    }
  }
  return best;
}

function formatDay(day, metrics) {
  const name = WEATHER_NAMES[metrics.weather];
  return "DAY " + day + " weather=" + name + " tickets=" + metrics.tickets
    + " revenue_cents=" + metrics.revenue + " delta=" + metrics.delta;
}

function statsLines(state) {
  if (!state.initialized) {
    return ["ERR E_STATE"];
  }
  const draws = state.bookings.map((booking) => booking.draw);
  const counts = state.genreSummary();
  const average = integerMean(draws);
  const median = medianValue(draws);
  let minimum = 0;
  let maximum = 0;
  if (draws.length > 0) {
    minimum = draws[0];
    maximum = draws[0];
    for (let index = 1; index < draws.length; index += 1) {
      if (draws[index] < minimum) {
        minimum = draws[index];
      }
      if (draws[index] > maximum) {
        maximum = draws[index];
      }
    }
  }
  const genreKeys = Object.keys(counts);
  const genre = genreKeys.length > 0 ? topGenre(counts) : "none";
  return ["STATS bookings=" + state.count() + " budget=" + state.budget
    + " spent=" + state.spent + " revenue_cents=" + state.revenueCents
    + " tickets=" + state.tickets + " rep=" + state.reputation
    + " day=" + state.day + " price_cents=" + state.priceCents
    + " avg_draw=" + average + " median_draw=" + median
    + " min_draw=" + minimum + " max_draw=" + maximum
    + " genres=" + genreKeys.length + " top_genre=" + genre];
}

function modeState(state) {
  if (state.count() === 0) {
    return "empty";
  }
  if (state.budget < 0) {
    return "debt";
  }
  return "active";
}

module.exports = { integerMean, medianValue, topGenre, formatDay, statsLines, modeState };
