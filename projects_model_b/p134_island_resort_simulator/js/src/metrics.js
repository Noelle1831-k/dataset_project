"use strict";
function mean(values) {
  if (!values.length) return 0;
  return Math.floor(values.reduce((total, value) => total + value, 0) / values.length);
}

function median(values) {
  if (!values.length) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  if (!values.length) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) * percent / 100)];
}

function outliers(values) {
  const center = mean(values);
  return values.filter((value) => Math.abs(value - center) > 250).length;
}

function formatStats(facilities) {
  const appeals = facilities.map((item) => item.appeal);
  const capacities = facilities.map((item) => item.capacity);
  const totalCost = facilities.reduce((total, item) => total + item.cost, 0);
  let topId = "-";
  if (facilities.length) {
    topId = facilities.slice().sort((left, right) => {
      if (right.appeal !== left.appeal) return right.appeal - left.appeal;
      return left.fid < right.fid ? -1 : left.fid > right.fid ? 1 : 0;
    })[0].fid;
  }
  const lo = appeals.length ? Math.min(...appeals) : 0;
  const hi = appeals.length ? Math.max(...appeals) : 0;
  return `STATS count=${facilities.length} capacity=${capacities.reduce((total, value) => total + value, 0)} appeal_mean=${mean(appeals)} appeal_median=${median(appeals)} appeal_p90=${percentile(appeals, 90)} appeal_min=${lo} appeal_max=${hi} outliers=${outliers(appeals)} cost_total=${totalCost} top_id=${topId}`;
}

module.exports = { mean, median, percentile, outliers, formatStats };
