const { CATEGORIES } = require("./parser");

function sourceOccurrences(records) {
  const counts = {};
  for (const record of records) {
    const source = record.source;
    counts[source] = (counts[source] || 0) + 1;
  }
  return counts;
}

function medianSeverity(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function buildStats(records, undoDepth) {
  let total = 0;
  let maximum = 0;
  let minimum = 0;
  const severities = [];
  const categoryCounts = {};
  for (const name of CATEGORIES) {
    categoryCounts[name] = 0;
  }
  for (const record of records) {
    const severity = record.severity;
    total += severity;
    severities.push(severity);
    categoryCounts[record.category] += 1;
    if (severities.length === 1 || severity > maximum) {
      maximum = severity;
    }
    if (severities.length === 1 || severity < minimum) {
      minimum = severity;
    }
  }
  const count = severities.length;
  const mean = count > 0 ? Math.floor(total * 100 / count) : 0;
  return {
    count, total, mean,
    median: medianSeverity(severities),
    max: maximum, min: minimum, undo: undoDepth,
    categories: categoryCounts,
  };
}

function categoryReport(stats) {
  const lines = [];
  for (const name of CATEGORIES) {
    lines.push("CAT " + name + " " + String(stats.categories[name]));
  }
  return lines;
}

module.exports = { sourceOccurrences, medianSeverity, buildStats, categoryReport };
