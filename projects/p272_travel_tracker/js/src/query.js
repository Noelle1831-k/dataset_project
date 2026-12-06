"use strict";

const { parseIntStrict, inBounds, validName } = require("./parser");

function formatTrip(trip) {
  return `TRIP ${trip.id} ${trip.dest} ${trip.year} ${trip.days} ${trip.rating} ${trip.cost}`;
}

function parseFilter(argv) {
  if (argv.length === 0) {
    return { mode: "ALL", value: null, error: null };
  }
  if (argv.length !== 2) {
    return { mode: null, value: null, error: "ERR SYNTAX" };
  }
  const key = argv[0];
  const token = argv[1];
  if (key === "YEAR") {
    const value = parseIntStrict(token);
    if (value === null) {
      return { mode: null, value: null, error: "ERR SYNTAX" };
    }
    if (!inBounds("year", value)) {
      return { mode: null, value: null, error: "ERR DOMAIN" };
    }
    return { mode: "YEAR", value, error: null };
  }
  if (key === "RATING") {
    const value = parseIntStrict(token);
    if (value === null) {
      return { mode: null, value: null, error: "ERR SYNTAX" };
    }
    if (!inBounds("rating", value)) {
      return { mode: null, value: null, error: "ERR DOMAIN" };
    }
    return { mode: "RATING", value, error: null };
  }
  return { mode: null, value: null, error: "ERR ARG" };
}

function matches(trip, mode, value) {
  if (mode === "YEAR") {
    return trip.year === value;
  }
  if (mode === "RATING") {
    return trip.rating >= value;
  }
  return true;
}

function select(store, mode, value) {
  const chosen = [];
  for (const trip of store.ordered()) {
    if (matches(trip, mode, value)) {
      chosen.push(trip);
    }
  }
  return chosen;
}

function renderList(store, mode, value) {
  const chosen = select(store, mode, value);
  const lines = [`LIST ${chosen.length}`];
  for (const trip of chosen) {
    lines.push(formatTrip(trip));
  }
  return lines;
}

function lookup(store, token) {
  if (!validName(token, 16)) {
    return null;
  }
  return store.get(token);
}

module.exports = { formatTrip, parseFilter, matches, select, renderList, lookup };
