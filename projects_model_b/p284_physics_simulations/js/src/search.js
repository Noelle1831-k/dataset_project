"use strict";

// Inclusive predicate filtering and deterministic multi-key rank selection.
const SORT_KEYS = ["id", "mass", "x", "v", "ke"];
const FILTER_LIMITS = {
  mass: [0, 10000],
  x: [-1000000000000, 1000000000000],
  v: [-1000000, 1000000],
  q: [-1000, 1000],
};

function passes(body, spec) {
  for (const name of ["mass", "x", "v", "q"]) {
    const lower = spec[name + "_min"];
    const upper = spec[name + "_max"];
    if (lower !== undefined && body[name] < lower) {
      return false;
    }
    if (upper !== undefined && body[name] > upper) {
      return false;
    }
  }
  return true;
}

function criterion(body, key) {
  if (key === "id") {
    return body.ident;
  }
  if (key === "ke") {
    return require("./domain").energy(body);
  }
  return body[key];
}

function compareIds(left, right) {
  if (left.ident < right.ident) return -1;
  if (left.ident > right.ident) return 1;
  return 0;
}

function selectBodies(bodies, spec, sortKey, descending, limit) {
  const matched = bodies.filter((body) => passes(body, spec));
  const ordered = matched.slice().sort((left, right) => {
    const a = criterion(left, sortKey);
    const b = criterion(right, sortKey);
    let order = 0;
    if (a < b) order = -1;
    if (a > b) order = 1;
    if (descending) order = -order;
    return order === 0 ? compareIds(left, right) : order;
  });
  return { matched: matched.length, visible: ordered.slice(0, limit) };
}

module.exports = { SORT_KEYS, FILTER_LIMITS, passes, criterion, selectBodies };
