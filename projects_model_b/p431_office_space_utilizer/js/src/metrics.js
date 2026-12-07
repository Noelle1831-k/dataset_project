"use strict";

const { OVER_UTIL, UNDER_UTIL, utilizationBps } = require("./domain");

function evaluateMetrics(records) {
  const values = records
    .map((workspace) => utilizationBps(workspace))
    .sort((left, right) => left - right);

  function count() {
    return records.length;
  }

  function meanBps() {
    if (values.length === 0) return 0;
    let total = 0;
    for (const value of values) {
      total += value;
    }
    return Math.floor(total / values.length);
  }

  function medianBps() {
    if (values.length === 0) return 0;
    return values[Math.floor((values.length - 1) / 2)];
  }

  function p90Bps() {
    if (values.length === 0) return 0;
    return values[Math.floor((9 * values.length - 1) / 10)];
  }

  function alerts() {
    let over = 0;
    let under = 0;
    for (const value of values) {
      if (value >= OVER_UTIL) over += 1;
      else if (value < UNDER_UTIL) under += 1;
    }
    return { over, under };
  }

  function renderReport(totals) {
    const utilization = totals.seats > 0
      ? Math.floor((totals.occupied * 10000) / totals.seats)
      : 0;
    const { over, under } = alerts();
    return `OK REPORT count=${totals.count} seats=${totals.seats} occupied=${totals.occupied} ` +
      `utilization_bps=${utilization} mean_bps=${meanBps()} median_bps=${medianBps()} ` +
      `p90_bps=${p90Bps()} over=${over} under=${under}`;
  }

  return { count, meanBps, medianBps, p90Bps, alerts, renderReport };
}

module.exports = { evaluateMetrics };
