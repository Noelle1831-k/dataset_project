"use strict";

// Read-only filtering, ordering and rendering of trip rows.

const { statusOf, isFlagged } = require("./store");

const MODES = ["ALL", "PAST", "FUTURE", "ACTIVE", "FLAGGED"];

function normalizeMode(text) {
  if (MODES.indexOf(text) >= 0) {
    return text;
  }
  return null;
}

function matches(trip, mode) {
  if (mode === "ALL") {
    return true;
  }
  if (mode === "FLAGGED") {
    return isFlagged(trip);
  }
  return statusOf(trip) === mode;
}

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function compareRows(left, right) {
  if (left.start !== right.start) {
    return left.start - right.start;
  }
  if (left.end !== right.end) {
    return left.end - right.end;
  }
  return compareText(left.id, right.id);
}

function selectTrips(store, mode) {
  const chosen = store.trips.filter((trip) => matches(trip, mode));
  chosen.sort(compareRows);
  return chosen;
}

function formatActs(trip) {
  if (trip.acts.length === 0) {
    return "-";
  }
  return trip.acts.join(",");
}

function formatTrip(trip) {
  return "TRIP " + trip.id + " " + trip.dest + " " + trip.start + " " +
    trip.end + " " + statusOf(trip) + " " + trip.budget + " " + trip.score +
    " " + trip.acts.length + " " + formatActs(trip);
}

function renderList(store, mode) {
  const lines = selectTrips(store, mode).map((trip) => formatTrip(trip));
  lines.push("COUNT " + lines.length);
  return lines;
}

module.exports = { MODES, normalizeMode, matches, compareRows, selectTrips, formatTrip, renderList };
