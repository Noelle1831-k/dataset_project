"use strict";

const { LIMITS, validKind } = require("./domain");
const { fail, parseInteger, parseName, splitPair } = require("./lexer");

const BOUNDS = Object.freeze({
  mag_min: LIMITS.magnitude, mag_max: LIMITS.magnitude,
  ra_min: LIMITS.ra, ra_max: LIMITS.ra,
  dec_min: LIMITS.dec, dec_max: LIMITS.dec,
});

function parseFilter(tokens) {
  const spec = {};
  for (const token of tokens) {
    const [key, raw] = splitPair(token);
    if (key === "kind") spec[key] = validKind(raw);
    else if (key === "constellation") spec[key] = parseName(raw, true, 20);
    else if (Object.prototype.hasOwnProperty.call(BOUNDS, key)) {
      const [low, high] = BOUNDS[key];
      spec[key] = parseInteger(raw, low, high);
    } else fail("BAD_FIELD");
  }
  return spec;
}

function matches(object, spec) {
  if (spec.kind !== undefined && object.kind !== spec.kind) return false;
  if (spec.constellation !== undefined && object.constellation !== spec.constellation) return false;
  if (spec.mag_min !== undefined && object.magnitude < spec.mag_min) return false;
  if (spec.mag_max !== undefined && object.magnitude > spec.mag_max) return false;
  if (spec.ra_min !== undefined && object.ra < spec.ra_min) return false;
  if (spec.ra_max !== undefined && object.ra > spec.ra_max) return false;
  if (spec.dec_min !== undefined && object.dec < spec.dec_min) return false;
  if (spec.dec_max !== undefined && object.dec > spec.dec_max) return false;
  return true;
}

function rankCompare(left, right) {
  if (left.magnitude !== right.magnitude) return left.magnitude - right.magnitude;
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function filterObjects(registry, spec) {
  return registry.list().filter((object) => matches(object, spec)).sort(rankCompare);
}

function leaderboard(registry, limit) {
  return registry.list().sort(rankCompare).slice(0, limit);
}

module.exports = { BOUNDS, parseFilter, matches, rankCompare, filterObjects, leaderboard };
