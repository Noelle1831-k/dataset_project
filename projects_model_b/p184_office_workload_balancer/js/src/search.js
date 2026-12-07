"use strict";

const { STATUS_OPEN, utilization } = require("./domain");
const { makeError, asInt, rejectExtra } = require("./lexer");
const { compareIds } = require("./registry");

/** Decode optional inclusive FILTER bounds with neutral defaults. */
function parseFilter(args) {
  rejectExtra(args, ["capacity_min", "skill_min", "load_max"]);
  return {
    capacityMin: asInt(args.capacity_min ?? "0", 0, 1000000),
    skillMin: asInt(args.skill_min ?? "0", 0, 1000000),
    loadMax: asInt(args.load_max ?? "1000000", 0, 1000000),
  };
}

/** Scan employees once and return id-ordered predicate matches. */
function applyFilter(registry, args, formatter) {
  const bounds = parseFilter(args);
  const matches = [];
  for (const employee of registry.sortedEmployees()) {
    const load = registry.load(employee.empId);
    if (employee.capacity >= bounds.capacityMin && employee.skill >= bounds.skillMin && load <= bounds.loadMax) {
      matches.push({ employee, load });
    }
  }
  const lines = [`OK FILTER matched=${matches.length}`];
  for (const match of matches) lines.push(formatter(match.employee, match.load));
  return lines;
}

/** Compute the selected integer ranking metric. */
function metricValue(employee, load, metric) {
  const util = utilization(load, employee.capacity);
  if (metric === "load") return load;
  if (metric === "util") return util;
  return employee.skill * 100 + Math.floor((10000 - Math.abs(util - 5000)) / 2);
}

/** Rank by descending metric then ascending id, returning top K rows. */
function rankEmployees(registry, top, metric) {
  const rows = registry.sortedEmployees().map((employee) => {
    const load = registry.load(employee.empId);
    return { employee, load, value: metricValue(employee, load, metric) };
  });
  rows.sort((left, right) => (right.value - left.value) || compareIds(left.employee.empId, right.employee.empId));
  return rows.slice(0, top);
}

/** Validate top-K bounds and the three supported ranking metrics. */
function parseLeaderboard(args) {
  rejectExtra(args, ["top", "metric"]);
  if (!Object.prototype.hasOwnProperty.call(args, "top") || !Object.prototype.hasOwnProperty.call(args, "metric")) {
    throw makeError("SYNTAX");
  }
  const top = asInt(args.top, 1, 100);
  const metric = args.metric.toLowerCase();
  if (metric !== "load" && metric !== "util" && metric !== "score") throw makeError("ARG");
  return { top, metric };
}

/** Format a summary header and stable ranked employee lines. */
function runLeaderboard(registry, args, metrics) {
  const { top, metric } = parseLeaderboard(args);
  if (registry.employees.size === 0) throw makeError("EMPTY");
  const rows = rankEmployees(registry, top, metric);
  const loads = registry.sortedEmployees().map((employee) => registry.load(employee.empId));
  const lines = [metrics.summaryLine(registry, loads), `METRIC name=${metric} top=${rows.length}`];
  rows.forEach((row, index) => {
    const util = utilization(row.load, row.employee.capacity);
    lines.push(`RANK ${index + 1} emp=${row.employee.empId} name=${row.employee.name} ` +
      `load=${row.load} util=${util} score=${row.value}`);
  });
  return lines;
}

module.exports = { parseFilter, applyFilter, metricValue, rankEmployees, parseLeaderboard, runLeaderboard };
