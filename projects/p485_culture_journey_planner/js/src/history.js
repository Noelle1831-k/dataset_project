"use strict";

function historySize(state) {
  return state.history.length;
}

function undo(state) {
  const entry = state.popRecord();
  if (entry === null) {
    return "ERR NO_UNDO";
  }
  const action = entry.action;
  if (action === "ADD_SITE") {
    state.dropSite(entry.site);
  } else if (action === "ADD_TRIP") {
    state.dropTrip(entry.trip);
  } else if (action === "PLAN") {
    const trip = state.trip(entry.trip);
    if (trip === undefined) {
      return "ERR NO_UNDO";
    }
    const visit = state.findVisit(trip, entry.site);
    if (visit !== null) {
      trip.visits = trip.visits.filter((item) => item !== visit);
    }
  } else if (action === "UNPLAN") {
    const trip = state.trip(entry.trip);
    if (trip === undefined) {
      return "ERR NO_UNDO";
    }
    trip.visits.push({ site: entry.site, day: entry.day });
  } else if (action === "RATE") {
    const site = state.site(entry.site);
    if (site === undefined) {
      return "ERR NO_UNDO";
    }
    site.rating = entry.old;
  } else {
    return "ERR NO_UNDO";
  }
  return "OK " + action;
}

module.exports = { historySize, undo };
