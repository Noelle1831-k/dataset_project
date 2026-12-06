"use strict";

const { KINDS } = require("./parser");
const { idiv } = require("./store");

function kindCounts(catalog) {
  const counts = {};
  for (let i = 0; i < KINDS.length; i += 1) {
    counts[KINDS[i]] = 0;
  }
  const ids = catalog.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const obj = catalog.find(ids[i]);
    if (obj === null) {
      continue;
    }
    if (Object.prototype.hasOwnProperty.call(counts, obj.kind)) {
      counts[obj.kind] += 1;
    }
  }
  return counts;
}

function magnitudeSummary(catalog) {
  const mags = [];
  let total = 0;
  const ids = catalog.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const obj = catalog.find(ids[i]);
    if (obj === null) {
      continue;
    }
    mags.push(obj.mag);
    total += obj.mag;
  }
  if (mags.length === 0) {
    return { count: 0, mean: 0, median: 0 };
  }
  mags.sort((a, b) => a - b);
  const count = mags.length;
  const mean = idiv(total, count);
  const mid = Math.floor(count / 2);
  let median = mags[mid];
  if (count % 2 === 0) {
    median = idiv(mags[mid - 1] + mags[mid], 2);
  }
  return { count, mean, median };
}

function brightestId(catalog) {
  let best = null;
  const ids = catalog.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const obj = catalog.find(ids[i]);
    if (obj === null) {
      continue;
    }
    if (best === null) {
      best = obj;
    } else if (obj.mag < best.mag) {
      best = obj;
    } else if (obj.mag === best.mag && obj.id < best.id) {
      best = obj;
    }
  }
  if (best === null) {
    return "none";
  }
  return String(best.id);
}

function outlierCount(catalog, band) {
  if (band === null || band === undefined) {
    return 0;
  }
  const lo = band[0];
  const hi = band[1];
  let n = 0;
  const ids = catalog.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const obj = catalog.find(ids[i]);
    if (obj === null) {
      continue;
    }
    if (obj.mag < lo || obj.mag > hi) {
      n += 1;
    }
  }
  return n;
}

function statsLine(catalog) {
  const counts = kindCounts(catalog);
  const summary = magnitudeSummary(catalog);
  const parts = ["STATS", "count=" + summary.count];
  for (let i = 0; i < KINDS.length; i += 1) {
    parts.push(KINDS[i] + "=" + counts[KINDS[i]]);
  }
  parts.push("mean=" + summary.mean);
  parts.push("median=" + summary.median);
  parts.push("brightest=" + brightestId(catalog));
  return parts.join(" ");
}

module.exports = { kindCounts, magnitudeSummary, brightestId, outlierCount, statsLine };
