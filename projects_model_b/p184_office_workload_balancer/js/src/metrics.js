"use strict";

/** Integer floor mean for a non-empty load vector. */
function meanValue(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

/** Integer floor median for odd and even load vectors. */
function medianValue(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

/** Nearest-rank 90th percentile using integer indexing. */
function percentile90(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor((9 * ordered.length + 9) / 10) - 1;
  return ordered[index];
}

/** Rollup and canonical formatting service used by FILTER and LEADERBOARD. */
function createMetricsCalculator() {
  function summaryLine(registry, loads) {
    const totals = registry.counts();
    let total = 0;
    for (const load of loads) total += load;
    return `SUMMARY employees=${totals.employees} tasks=${totals.tasks} open=${totals.open} ` +
      `total_load=${total} mean_load=${meanValue(loads)} ` +
      `median_load=${medianValue(loads)} p90_load=${percentile90(loads)}`;
  }

  function employeeLine(employee, load) {
    const util = Math.floor((load * 10000) / employee.capacity);
    return `EMP emp=${employee.empId} name=${employee.name} skill=${employee.skill} ` +
      `capacity=${employee.capacity} load=${load} util=${util}`;
  }

  return { summaryLine, employeeLine };
}

module.exports = { meanValue, medianValue, percentile90, createMetricsCalculator };
