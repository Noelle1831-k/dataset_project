"use strict";

// Driver inspection command with reusable target resolution and formatting.

const parser = require("./parser");
const store = require("./store");

function resolveDriver(garage, tokens) {
  if (tokens.length !== 2) {
    return { error: "ERR SYNTAX", driver: null };
  }
  const did = parser.parseId(tokens[1], 16);
  if (did === null) {
    return { error: "ERR BAD_ID", driver: null };
  }
  const driver = store.findDriver(garage, did);
  if (driver === null) {
    return { error: "ERR NOT_FOUND", driver: null };
  }
  return { error: null, driver: driver };
}

function formatDriver(drv) {
  const id = drv.id;
  const vehicle = drv.vehicle;
  const skill = drv.skill;
  const consistency = drv.consistency;
  const boost = drv.boost;
  const runs = drv.runs;
  const bestTotal = drv.best_total;
  const bestLap = drv.best_lap;
  const cleanLaps = drv.clean_laps;
  const line = `DRIVER ${id} ${vehicle} ${skill} ${consistency} ` +
    `${boost} ${runs} ${bestTotal} ${bestLap} ${cleanLaps}`;
  return line;
}

function doQuery(garage, tokens) {
  const found = resolveDriver(garage, tokens);
  if (found.error !== null) {
    return found.error;
  }
  return formatDriver(found.driver);
}

module.exports = { resolveDriver, formatDriver, doQuery };
