"use strict";

const { parseInteger, validCountry, validKind } = require("./parser");

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function visitRows(state, trip) {
  const rows = [];
  for (const visit of trip.visits) {
    const site = state.site(visit.site);
    if (site === undefined) {
      continue;
    }
    rows.push({ day: visit.day, site });
  }
  rows.sort((left, right) => {
    if (left.day !== right.day) {
      return left.day - right.day;
    }
    if (left.site.rating !== right.site.rating) {
      return right.site.rating - left.site.rating;
    }
    return compareIds(left.site.id, right.site.id);
  });
  return rows;
}

function cmdQuery(state, parts) {
  if (parts.length !== 2) {
    return "ERR SYNTAX";
  }
  const trip = state.trip(parts[1]);
  if (trip === undefined) {
    return "ERR NO_TRIP";
  }
  const lines = [];
  lines.push(
    "TRIP " + trip.id + " " + trip.country + " " + trip.days + " " +
      state.spent(trip) + " " + trip.visits.length
  );
  for (const row of visitRows(state, trip)) {
    const site = row.site;
    lines.push(
      "V " + row.day + " " + site.id + " " + site.kind + " " + site.rating +
        " " + site.fee + " " + site.duration
    );
  }
  return lines.join("\n");
}

function cmdFind(state, parts) {
  if (parts.length !== 5) {
    return "ERR SYNTAX";
  }
  const country = parts[1];
  const kind = parts[2];
  if (!validCountry(country)) {
    return "ERR ARG";
  }
  if (kind !== "*" && !validKind(kind)) {
    return "ERR KIND";
  }
  const maxFee = parseInteger(parts[3], 0, 100000000);
  const minRating = parseInteger(parts[4], 0, 10000);
  if (maxFee === null || minRating === null) {
    return "ERR RANGE";
  }
  const matched = [];
  for (const site of state.siteList()) {
    if (site.country !== country) {
      continue;
    }
    if (kind !== "*" && site.kind !== kind) {
      continue;
    }
    if (site.fee > maxFee || site.rating < minRating) {
      continue;
    }
    matched.push(site);
  }
  matched.sort((left, right) => {
    if (left.rating !== right.rating) {
      return right.rating - left.rating;
    }
    return compareIds(left.id, right.id);
  });
  const lines = ["FIND " + matched.length];
  for (const site of matched) {
    lines.push("F " + site.id + " " + site.rating + " " + site.fee + " " + site.duration);
  }
  return lines.join("\n");
}

module.exports = { visitRows, cmdQuery, cmdFind };
