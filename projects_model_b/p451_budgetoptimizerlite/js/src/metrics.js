"use strict";

const domain = require("./domain");
const search = require("./search");

const TOP_SIZE = 3;
const BPS_DEN = 10000;

function errSyntax(usage) {
  return `ERR SYNTAX ${usage}`;
}

function errBadArg(field) {
  return `ERR BAD_ARG ${field}`;
}

function errDupId(ident) {
  return `ERR DUP_ID ${ident}`;
}

function errNoId(ident) {
  return `ERR NO_ID ${ident}`;
}

function errUnknown(head) {
  return `ERR UNKNOWN_CMD ${head}`;
}

function floorBps(spent, limit) {
  if (limit <= 0) {
    return 0;
  }
  const numerator = spent * BPS_DEN;
  const remainder = numerator % limit;
  return (numerator - remainder) / limit;
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function percentile90(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const n = ordered.length;
  let rank = Math.ceil((90 * n) / 100);
  if (rank < 1) {
    rank = 1;
  }
  if (rank > n) {
    rank = n;
  }
  return ordered[rank - 1];
}

function evaluateMetrics(values) {
  if (values.length === 0) {
    return { mean: 0, median: 0, p90: 0, max: 0, min: 0 };
  }
  let total = 0;
  values.forEach((value) => {
    total += value;
  });
  return {
    mean: Math.floor(total / values.length),
    median: medianOf(values),
    p90: percentile90(values),
    max: Math.max(...values),
    min: Math.min(...values),
  };
}

function renderSummary(registry, alerts) {
  const envelopes = registry.items();
  const limit = registry.totalLimit();
  const spent = registry.totalSpent();
  return `SUMMARY envelopes=${envelopes.length} limit=${limit} spent=${spent} ` +
    `remaining=${limit - spent} util=${floorBps(spent, limit)} ` +
    `over=${search.countOver(envelopes)} near=${registry.countStatus("NEAR")} alerts=${alerts}`;
}

function renderStats(values) {
  const stats = evaluateMetrics(values);
  return `STATS mean=${stats.mean} median=${stats.median} p90=${stats.p90} ` +
    `max=${stats.max} min=${stats.min}`;
}

function renderTop(envelopes, k) {
  const leaders = search.topK(envelopes, k);
  if (leaders.length === 0) {
    return ["TOP k=0"];
  }
  return leaders.map((env, index) =>
    `TOP k=${index + 1} id=${env.ident} util=${domain.utilBps(env)} spent=${env.spent}`);
}

function buildReport(registry, alerts) {
  const envelopes = registry.items();
  const lines = [renderSummary(registry, alerts), renderStats(registry.spentValues())];
  return lines.concat(renderTop(envelopes, TOP_SIZE));
}

module.exports = {
  errSyntax,
  errBadArg,
  errDupId,
  errNoId,
  errUnknown,
  floorBps,
  medianOf,
  percentile90,
  evaluateMetrics,
  renderSummary,
  renderStats,
  renderTop,
  buildReport,
};
