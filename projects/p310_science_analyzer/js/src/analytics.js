const { byDeviation, sortByValue } = require("./ranking");

function truncDiv(numerator, denominator) {
  if (denominator === 0) {
    return 0;
  }
  const negative = (numerator < 0) !== (denominator < 0);
  const quotient = Math.floor(Math.abs(numerator) / Math.abs(denominator));
  return negative ? -quotient : quotient;
}

function medianOfSorted(values) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return values[middle];
  }
  return truncDiv(values[middle - 1] + values[middle], 2);
}

function computeStats(store, metric) {
  const items = store.forMetric(metric);
  const count = items.length;
  if (count === 0) {
    return { count: 0, total: 0, minimum: 0, maximum: 0, mean: 0, median: 0 };
  }
  let total = 0;
  let minimum = items[0].value;
  let maximum = items[0].value;
  for (const item of items) {
    total += item.value;
    if (item.value < minimum) {
      minimum = item.value;
    }
    if (item.value > maximum) {
      maximum = item.value;
    }
  }
  const values = sortByValue(items).map((item) => item.value);
  const mean = truncDiv(total, count);
  const median = medianOfSorted(values);
  return { count, total, minimum, maximum, mean, median };
}

function cmdStats(store, metric) {
  const stats = computeStats(store, metric);
  const fields = [metric, stats.count, stats.total, stats.minimum];
  fields.push(stats.maximum, stats.mean, stats.median);
  return ["STATS " + fields.join(" ")];
}

function cmdOutliers(store, metric, factor) {
  const items = store.forMetric(metric);
  const ordered = sortByValue(items);
  const values = ordered.map((item) => item.value);
  const center = medianOfSorted(values);
  const deviations = values.map((value) => Math.abs(value - center));
  deviations.sort((a, b) => a - b);
  const mad = medianOfSorted(deviations);
  const threshold = factor * mad;
  const flagged = items.filter((item) => Math.abs(item.value - center) > threshold);
  const ranked = byDeviation(flagged, center);
  const lines = ["OUTLIERS " + metric + " " + String(factor) + " " + String(ranked.length)];
  for (const item of ranked) {
    const deviation = Math.abs(item.value - center);
    lines.push("OUT " + item.ident + " " + String(item.value) + " " + String(deviation));
  }
  return lines;
}

function cmdReport(store) {
  const metrics = store.metrics();
  const lines = ["REPORT " + String(metrics.length)];
  for (const metric of metrics) {
    const stats = computeStats(store, metric);
    const fields = [metric, stats.count, stats.total, stats.minimum];
    fields.push(stats.maximum, stats.mean);
    lines.push("METRIC " + fields.join(" "));
  }
  return lines;
}

module.exports = { truncDiv, medianOfSorted, computeStats, cmdStats, cmdOutliers, cmdReport };
