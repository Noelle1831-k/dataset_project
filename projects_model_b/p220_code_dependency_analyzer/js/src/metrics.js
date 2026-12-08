// Statistical rollups over module line counts and protocol formatting.
"use strict";

const { ERR_EMPTY } = require("./domain");

function renderOk(parts) {
  return "OK " + parts.join(" ");
}

function renderErr(parts) {
  return "ERR " + parts.join(" ");
}

function collectLoc(registry) {
  return registry.sortedNames().map((name) => registry.get(name).loc);
}

function meanScaled(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor((total * 100) / count);
}

function medianLoc(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  return ordered[Math.floor(ordered.length / 2)];
}

function percentileLoc(values, pct) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  let idx = Math.floor((pct * ordered.length + 99) / 100) - 1;
  if (idx < 0) {
    idx = 0;
  }
  if (idx >= ordered.length) {
    idx = ordered.length - 1;
  }
  return ordered[idx];
}

function outlierCount(values, floorMean) {
  if (floorMean <= 0) {
    return values.filter((value) => value > 0).length;
  }
  const threshold = floorMean * 2;
  return values.filter((value) => value > threshold).length;
}

function metricsLines(registry) {
  if (registry.isEmpty()) {
    return { ok: false, lines: [renderErr([ERR_EMPTY, "METRICS"])] };
  }
  const values = collectLoc(registry);
  const count = values.length;
  const total = values.reduce((acc, value) => acc + value, 0);
  const floorMean = Math.floor(total / count);
  const head = "METRICS nodes=" + count + " loc_total=" + total + " mean=" +
    meanScaled(total, count) + " median=" + medianLoc(values) + " p90=" +
    percentileLoc(values, 90) + " outliers=" + outlierCount(values, floorMean);
  const minValue = Math.min.apply(null, values);
  const maxValue = Math.max.apply(null, values);
  const range = "LOC_RANGE min=" + minValue + " max=" + maxValue + " spread=" +
    (maxValue - minValue);
  return { ok: true, lines: [renderOk([head]), range] };
}

module.exports = {
  renderOk,
  renderErr,
  collectLoc,
  meanScaled,
  medianLoc,
  percentileLoc,
  outlierCount,
  metricsLines,
};
