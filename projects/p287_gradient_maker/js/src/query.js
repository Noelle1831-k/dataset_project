"use strict";

const DARK_LIMIT = 128;

function matchFilter(g, flt) {
  if (flt === "all") {
    return true;
  }
  if (flt === "linear") {
    return g.gtype === "linear";
  }
  if (flt === "radial") {
    return g.gtype === "radial";
  }
  if (flt === "dark") {
    return g.meanLum() < DARK_LIMIT;
  }
  return g.meanLum() >= DARK_LIMIT;
}

function candidates(store, flt) {
  const out = [];
  const ids = store.ids();
  let i = 0;
  while (i < ids.length) {
    const g = store.get(ids[i]);
    if (matchFilter(g, flt)) {
      out.push(ids[i]);
    }
    i += 1;
  }
  return out;
}

function coverage(stops, pos) {
  let idx = 0;
  for (let i = 0; i < stops.length; i += 1) {
    if (stops[i][0] <= pos) {
      idx = i;
    } else {
      break;
    }
  }
  return idx;
}

function stopCount(store, flt) {
  let total = 0;
  const ids = candidates(store, flt);
  for (let i = 0; i < ids.length; i += 1) {
    total += store.get(ids[i]).count();
  }
  return total;
}

module.exports = { DARK_LIMIT, matchFilter, candidates, coverage, stopCount };
