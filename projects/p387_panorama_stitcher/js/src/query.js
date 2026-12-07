"use strict";

const { parseBounded } = require("./parser");

const COORD_LIMIT = 1000000;

function parseRegion(tokens) {
  if (tokens.length !== 5) {
    return { region: null, error: "SYNTAX" };
  }
  const values = [];
  for (let index = 1; index < 5; index += 1) {
    const value = parseBounded(tokens[index], -COORD_LIMIT, COORD_LIMIT);
    if (value === null) {
      return { region: null, error: "ARG" };
    }
    values.push(value);
  }
  const x0 = values[0];
  const y0 = values[1];
  const x1 = values[2];
  const y1 = values[3];
  if (x0 > x1 || y0 > y1) {
    return { region: null, error: "RANGE" };
  }
  return { region: [x0, y0, x1, y1], error: null };
}

function intersects(frame, x0, y0, x1, y1) {
  if (frame.x >= x1 || frame.x + frame.w <= x0) {
    return false;
  }
  if (frame.y >= y1 || frame.y + frame.h <= y0) {
    return false;
  }
  return true;
}

function rangeScan(store, region) {
  const x0 = region[0];
  const y0 = region[1];
  const x1 = region[2];
  const y1 = region[3];
  const hits = [];
  for (const frame of store.frames) {
    if (intersects(frame, x0, y0, x1, y1)) {
      hits.push(frame.fid);
    }
  }
  hits.sort();
  return hits;
}

module.exports = { COORD_LIMIT, parseRegion, intersects, rangeScan };
