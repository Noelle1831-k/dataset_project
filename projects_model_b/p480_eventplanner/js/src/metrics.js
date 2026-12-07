"use strict";

function median(values) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(values) {
  if (values.length === 0) {
    return 0;
  }
  return values[Math.floor((9 * (values.length - 1)) / 10)];
}

function evaluateMetrics(event, fees) {
  const booked = fees.length;
  const spent = fees.reduce((total, fee) => total + fee, 0);
  const remain = event.budget - spent;
  const util = Math.floor((spent * 10000) / event.budget);
  const mean = booked === 0 ? 0 : Math.floor(spent / booked);
  const midpoint = median(fees);
  const p90 = percentile90(fees);
  return { booked, spent, remain, util, mean, median: midpoint, p90 };
}

function renderRec(category, vid, score, fee) {
  if (vid === null) {
    return "REC " + category + " NONE";
  }
  return "REC " + category + " " + vid + " score=" + score + " fee=" + fee;
}

function renderVendor(vendor) {
  return "V " + vendor.vid + " " + vendor.category + " fee=" + vendor.fee
    + " cap=" + vendor.capacity + " rating=" + vendor.rating;
}

function reportLines(registry, event) {
  const fees = registry.bookingsFor(event.eid)
    .map((booking) => booking.fee)
    .sort((left, right) => left - right);
  const stats = evaluateMetrics(event, fees);
  const line = "REPORT " + event.eid + " booked=" + stats.booked
    + " spent=" + stats.spent + " remain=" + stats.remain
    + " util=" + stats.util + " mean=" + stats.mean
    + " median=" + stats.median + " p90=" + stats.p90;
  return [line, "OK REPORT " + event.eid];
}

module.exports = { median, percentile90, evaluateMetrics, renderRec, renderVendor, reportLines };
