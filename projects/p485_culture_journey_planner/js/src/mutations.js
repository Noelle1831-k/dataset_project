"use strict";

const { MAX_SITES, MAX_TRIPS, MAX_VISITS } = require("./store");
const { parseInteger, validId, validCountry, validKind } = require("./parser");

function cmdAddSite(state, parts) {
  if (parts.length !== 7) {
    return "ERR SYNTAX";
  }
  const siteId = parts[1];
  const country = parts[2];
  const kind = parts[3];
  if (!validId(siteId)) {
    return "ERR ARG";
  }
  if (!validCountry(country)) {
    return "ERR ARG";
  }
  if (!validKind(kind)) {
    return "ERR KIND";
  }
  const rating = parseInteger(parts[4], 0, 10000);
  const fee = parseInteger(parts[5], 0, 1000000);
  const duration = parseInteger(parts[6], 1, 100000);
  if (rating === null || fee === null || duration === null) {
    return "ERR RANGE";
  }
  if (state.site(siteId) !== undefined) {
    return "ERR DUP_ID";
  }
  if (state.sites.size >= MAX_SITES) {
    return "ERR LIMIT";
  }
  state.addSite({ id: siteId, country, kind, rating, fee, duration });
  state.record({ action: "ADD_SITE", site: siteId });
  return "OK SITE " + siteId;
}

function cmdAddTrip(state, parts) {
  if (parts.length !== 6) {
    return "ERR SYNTAX";
  }
  const tripId = parts[1];
  const country = parts[2];
  if (!validId(tripId)) {
    return "ERR ARG";
  }
  if (!validCountry(country)) {
    return "ERR ARG";
  }
  const startDay = parseInteger(parts[3], 0, 36500);
  const days = parseInteger(parts[4], 1, 60);
  const budget = parseInteger(parts[5], 0, 100000000);
  if (startDay === null || days === null || budget === null) {
    return "ERR RANGE";
  }
  if (state.trip(tripId) !== undefined) {
    return "ERR DUP_ID";
  }
  if (state.trips.size >= MAX_TRIPS) {
    return "ERR LIMIT";
  }
  state.addTrip({ id: tripId, country, start: startDay, days, budget, visits: [] });
  state.record({ action: "ADD_TRIP", trip: tripId });
  return "OK TRIP " + tripId;
}

function cmdPlan(state, parts) {
  if (parts.length !== 4) {
    return "ERR SYNTAX";
  }
  const trip = state.trip(parts[1]);
  if (trip === undefined) {
    return "ERR NO_TRIP";
  }
  const site = state.site(parts[2]);
  if (site === undefined) {
    return "ERR NO_SITE";
  }
  const day = parseInteger(parts[3], 0, 59);
  if (day === null) {
    return "ERR RANGE";
  }
  if (site.country !== trip.country) {
    return "ERR COUNTRY";
  }
  if (day >= trip.days) {
    return "ERR DAY";
  }
  if (state.findVisit(trip, site.id) !== null) {
    return "ERR DUP_VISIT";
  }
  if (trip.visits.length >= MAX_VISITS) {
    return "ERR LIMIT";
  }
  const load = state.dayLoad(trip, day);
  if (load + site.duration > 480) {
    return "ERR FULL";
  }
  const spent = state.spent(trip);
  if (spent + site.fee > trip.budget) {
    return "ERR BUDGET";
  }
  trip.visits.push({ site: site.id, day });
  state.record({ action: "PLAN", trip: trip.id, site: site.id, day });
  return "OK " + trip.visits.length + " " + state.spent(trip);
}

function cmdUnplan(state, parts) {
  if (parts.length !== 3) {
    return "ERR SYNTAX";
  }
  const trip = state.trip(parts[1]);
  if (trip === undefined) {
    return "ERR NO_TRIP";
  }
  const visit = state.findVisit(trip, parts[2]);
  if (visit === null) {
    return "ERR NO_VISIT";
  }
  trip.visits = trip.visits.filter((item) => item !== visit);
  state.record({ action: "UNPLAN", trip: trip.id, site: visit.site, day: visit.day });
  return "OK " + trip.visits.length + " " + state.spent(trip);
}

function cmdRate(state, parts) {
  if (parts.length !== 3) {
    return "ERR SYNTAX";
  }
  const site = state.site(parts[1]);
  if (site === undefined) {
    return "ERR NO_SITE";
  }
  const rating = parseInteger(parts[2], 0, 10000);
  if (rating === null) {
    return "ERR RANGE";
  }
  state.record({ action: "RATE", site: site.id, old: site.rating });
  site.rating = rating;
  return "OK " + rating;
}

module.exports = { cmdAddSite, cmdAddTrip, cmdPlan, cmdUnplan, cmdRate };
