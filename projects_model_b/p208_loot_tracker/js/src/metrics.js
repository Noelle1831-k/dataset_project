"use strict";

function percentile(sortedValues, step) {
  if (sortedValues.length === 0) {
    return 0;
  }
  const index = Math.floor(((sortedValues.length - 1) * step) / 100);
  return sortedValues[index];
}

function medianOf(sortedValues) {
  const count = sortedValues.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return sortedValues[middle];
  }
  return Math.floor((sortedValues[middle - 1] + sortedValues[middle]) / 2);
}

function evaluateMetrics(items, clock) {
  const count = items.length;
  if (count === 0) {
    return null;
  }
  const values = items.map((item) => item.value).sort((left, right) => left - right);
  let totalQty = 0;
  let totalValue = 0;
  let expired = 0;
  for (const item of items) {
    totalQty += item.qty;
    totalValue += item.value;
    if (item.expires !== 0 && item.expires <= clock) {
      expired += 1;
    }
  }
  const summary = {
    count,
    qty: totalQty,
    value: totalValue,
    mean: Math.floor(totalValue / count),
    median: medianOf(values),
    p90: percentile(values, 90),
    expired,
    active: count - expired,
  };
  return summary;
}

function renderReport(summary) {
  return (
    "OK REPORT count=" + summary.count +
    " qty=" + summary.qty +
    " value=" + summary.value +
    " mean=" + summary.mean +
    " median=" + summary.median +
    " p90=" + summary.p90 +
    " expired=" + summary.expired +
    " active=" + summary.active
  );
}

module.exports = { percentile, medianOf, evaluateMetrics, renderReport };
