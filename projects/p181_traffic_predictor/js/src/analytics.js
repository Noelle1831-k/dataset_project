"use strict";

const query = require("./query");

function levelFor(value) {
  if (value >= 8000) {
    return "SEVERE";
  }
  if (value >= 6000) {
    return "HIGH";
  }
  if (value >= 4000) {
    return "MODERATE";
  }
  if (value >= 2000) {
    return "LIGHT";
  }
  return "CLEAR";
}

function totals(rows) {
  let vehicles = 0;
  let speeds = 0;
  let occ = 0;
  for (let i = 0; i < rows.length; i += 1) {
    const slot = rows[i][1];
    vehicles += slot[0];
    speeds += slot[1];
    occ += slot[2];
  }
  return [vehicles, speeds, occ];
}

function busiestHour(rows) {
  let hour = -1;
  let peak = -1;
  for (let i = 0; i < rows.length; i += 1) {
    const slot = rows[i][1];
    if (slot[0] > peak) {
      peak = slot[0];
      hour = rows[i][0];
    }
  }
  return hour;
}

function cmdStats(st, tokens) {
  const hit = query.find(st, tokens[1]);
  if (hit.err !== null) {
    return hit.err;
  }
  const rows = query.observedHours(hit.seg);
  const count = rows.length;
  if (count === 0) {
    return "STATS " + hit.seg.sid + " 0 0 0 -1 0";
  }
  const sums = totals(rows);
  const peak = busiestHour(rows);
  const meanSpeed = Math.floor(sums[1] / count);
  const meanOcc = Math.floor(sums[2] / count);
  return "STATS " + hit.seg.sid + " " + count + " " + sums[0] + " " + meanSpeed + " " + peak + " " + meanOcc;
}

module.exports = { levelFor, totals, busiestHour, cmdStats };
