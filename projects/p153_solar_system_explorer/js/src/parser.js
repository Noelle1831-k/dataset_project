"use strict";

const KINDS = ["PLANET", "MOON", "DWARF", "COMET", "ASTEROID"];
const METRICS = ["radius", "distance", "orbit", "year"];
const FIELDS = ["name", "kind", "parent", "orbit_days", "radius_km",
  "distance_km", "discovered"];
const INT_LIMIT = 1000000000000;

function tokenize(line) {
  const text = line.trim();
  if (!text) {
    return [];
  }
  return text.split(/\s+/);
}

function isIntToken(tok) {
  if (!tok) {
    return false;
  }
  let index = (tok[0] === "+" || tok[0] === "-") ? 1 : 0;
  if (index >= tok.length) {
    return false;
  }
  while (index < tok.length) {
    const ch = tok[index];
    if (ch < "0" || ch > "9") {
      return false;
    }
    index += 1;
  }
  return true;
}

function parseIntStrict(tok) {
  const value = Number(tok);
  if (value < -INT_LIMIT || value > INT_LIMIT) {
    return null;
  }
  return value;
}

function validId(value) {
  if (!value || value.length > 24) {
    return false;
  }
  for (let i = 0; i < value.length; i += 1) {
    const ch = value[i];
    const digit = ch >= "0" && ch <= "9";
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    if (digit || lower || upper || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function validName(value) {
  if (!value || value.length > 32) {
    return false;
  }
  for (let i = 0; i < value.length; i += 1) {
    const code = value.charCodeAt(i);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function validKind(value) {
  return KINDS.includes(value);
}

function validMetric(value) {
  return METRICS.includes(value);
}

function validField(value) {
  return FIELDS.includes(value);
}

function metricValue(body, metric) {
  if (metric === "radius") {
    return body.radius;
  }
  if (metric === "distance") {
    return body.distance;
  }
  if (metric === "orbit") {
    return body.orbit;
  }
  return body.discovered;
}

module.exports = {
  KINDS, METRICS, FIELDS, INT_LIMIT,
  tokenize, isIntToken, parseIntStrict, validId, validName,
  validKind, validMetric, validField, metricValue
};
