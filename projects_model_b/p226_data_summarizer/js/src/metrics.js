"use strict";
const { MAX_VALUE, requireToken } = require("./domain");
const { parseOptions } = require("./lexer");

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function numericStats(records) {
  const values = records.map((record) => record.value).sort((a, b) => a - b);
  if (values.length === 0) {
    return { count: 0, min: 0, max: 0, range: 0, sum: 0, mean: 0, median: 0, mode: 0 };
  }
  const count = values.length;
  let total = 0;
  for (const value of values) total += value;
  const middle = Math.floor(count / 2);
  let median = values[middle];
  if (count % 2 === 0) median = Math.floor((values[middle - 1] + values[middle]) / 2);
  const counts = new Map();
  let mode = values[0];
  let best = 0;
  for (const value of values) counts.set(value, (counts.get(value) || 0) + 1);
  for (const value of values) {
    const frequency = counts.get(value);
    if (frequency > best) {
      mode = value;
      best = frequency;
    }
  }
  return {
    count, min: values[0], max: values[count - 1],
    range: values[count - 1] - values[0], sum: total,
    mean: Math.floor(total / count), median, mode,
  };
}

function summaryRecords(registry, args) {
  const options = parseOptions(args, ["group", "tag"]);
  const group = options.group === undefined ? undefined : requireToken(options.group, "BAD_GROUP");
  const tag = options.tag === undefined ? undefined : requireToken(options.tag, "BAD_TAG");
  return registry.ordered().filter((record) => {
    if (group !== undefined && record.group !== group) return false;
    if (tag !== undefined && record.tag !== tag) return false;
    return true;
  });
}

function summaryLines(registry, args) {
  const records = summaryRecords(registry, args);
  const stats = numericStats(records);
  const lines = [`SUMMARY count=${stats.count} min=${stats.min} max=${stats.max} range=${stats.range} mean=${stats.mean} median=${stats.median} mode=${stats.mode}`];
  const groupNames = Array.from(new Set(records.map((record) => record.group))).sort(compareText);
  for (const name of groupNames) {
    const subset = records.filter((record) => record.group === name);
    const groupStats = numericStats(subset);
    lines.push(`GROUP name=${name} count=${groupStats.count} mean=${groupStats.mean} median=${groupStats.median} mode=${groupStats.mode}`);
  }
  const tagNames = Array.from(new Set(records.map((record) => record.tag))).sort(compareText);
  for (const name of tagNames) {
    let count = 0;
    for (const record of records) if (record.tag === name) count += 1;
    const share = records.length > 0 ? Math.floor((count * 10000) / records.length) : 0;
    lines.push(`TAG name=${name} count=${count} share_bp=${share}`);
  }
  lines.push(`END groups=${groupNames.length} tags=${tagNames.length}`);
  return lines;
}

function evaluateMetrics(registry) {
  return { summaryLines: (args) => summaryLines(registry, args) };
}

module.exports = { compareText, numericStats, summaryLines, evaluateMetrics };
