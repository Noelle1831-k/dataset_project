"use strict";

const {
  STATUSES,
  densityFor,
  moduleDensity,
  moduleTotal,
  statusFor,
} = require("./domain");

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const n = ordered.length;
  if (n % 2 === 1) return ordered[Math.floor(n / 2)];
  return Math.floor((ordered[n / 2 - 1] + ordered[n / 2]) / 2);
}

function percentile90(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const n = ordered.length;
  const index = Math.floor((90 * n + 99) / 100) - 1;
  return ordered[index];
}

function formatRow(module) {
  return (
    `ROW id=${module.id} lang=${module.lang} loc=${module.loc} ` +
    `comments=${module.comments} blanks=${module.blanks} deps=${module.deps} ` +
    `total=${moduleTotal(module)} density=${moduleDensity(module)}`
  );
}

function evaluateReport(modules) {
  let locTotal = 0;
  let comments = 0;
  let blanks = 0;
  let depsTotal = 0;
  for (const module of modules) {
    locTotal += module.loc;
    comments += module.comments;
    blanks += module.blanks;
    depsTotal += module.deps;
  }
  const allTotal = locTotal + comments + blanks;
  const density = densityFor(locTotal, allTotal);
  const counts = { EMPTY: 0, SMALL: 0, MEDIUM: 0, LARGE: 0 };
  for (const module of modules) counts[statusFor(module.loc)] += 1;
  const locs = modules.map((module) => module.loc);
  const deps = modules.map((module) => module.deps);
  const lines = [
    `SUMMARY modules=${modules.length} loc=${locTotal} total=${allTotal} density=${density}`,
    `TYPES EMPTY=${counts.EMPTY} SMALL=${counts.SMALL} MEDIUM=${counts.MEDIUM} LARGE=${counts.LARGE}`,
    `MEDIAN loc=${median(locs)} deps=${median(deps)}`,
    `P90 loc=${percentile90(locs)} deps=${percentile90(deps)}`,
  ];
  if (modules.length === 0) {
    lines.push("TOP none");
  } else {
    let top = modules[0];
    for (const module of modules.slice(1)) {
      if (module.loc > top.loc || (module.loc === top.loc && module.id < top.id)) {
        top = module;
      }
    }
    lines.push(`TOP id=${top.id} loc=${top.loc} total=${moduleTotal(top)}`);
  }
  return lines;
}

module.exports = { median, percentile90, formatRow, evaluateReport, STATUSES };
