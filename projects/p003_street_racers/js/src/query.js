"use strict";

const parser = require("./parser");

function matches(car, status) {
  if (status === "ANY") {
    return true;
  }
  return car.status() === status;
}

function scan_range(race, lo, hi, status) {
  const hits = [];
  for (const car of race.cars) {
    if (car.pos < lo || car.pos > hi) {
      continue;
    }
    if (!matches(car, status)) {
      continue;
    }
    hits.push(car);
  }
  hits.sort((a, b) => a.cid - b.cid);
  return hits;
}

function format_car(car) {
  return `CAR ${car.cid} ${car.name} ${car.pos} ${car.status()}`;
}

function handle_query(race, parts) {
  if (!race.initialized) {
    return { lines: [], err: "ERR STATE" };
  }
  if (parts.length !== 3 && parts.length !== 4) {
    return { lines: [], err: "ERR ARG" };
  }
  const lo = parser.parse_int(parts[1], 0, race.track_len);
  const hi = parser.parse_int(parts[2], 0, race.track_len);
  const status = parser.parse_status(parts.length === 4 ? parts[3] : null);
  if (lo === null || hi === null || status === null) {
    return { lines: [], err: "ERR ARG" };
  }
  if (lo > hi) {
    return { lines: [], err: "ERR RANGE" };
  }
  const hits = scan_range(race, lo, hi, status);
  const lines = [`QUERY ${hits.length}`];
  for (const car of hits) {
    lines.push(format_car(car));
  }
  return { lines, err: null };
}

module.exports = { matches, scan_range, format_car, handle_query };
