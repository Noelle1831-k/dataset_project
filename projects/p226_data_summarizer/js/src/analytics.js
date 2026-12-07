"use strict";

const parser = require("./parser");

function truncDiv(numer, denom) {
  if (denom <= 0) {
    return 0;
  }
  const negative = numer < 0;
  const magnitude = negative ? -numer : numer;
  const quotient = Math.floor(magnitude / denom);
  if (negative) {
    return -quotient;
  }
  return quotient;
}

function formatScaled(units) {
  const negative = units < 0;
  const magnitude = negative ? -units : units;
  const whole = Math.floor(magnitude / 100);
  const frac = magnitude % 100;
  const text = String(whole) + "." + String(frac).padStart(2, "0");
  if (negative) {
    return "-" + text;
  }
  return text;
}

function computeSummary(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const count = ordered.length;
  let total = 0;
  for (let index = 0; index < count; index += 1) {
    total += ordered[index];
  }
  const minimum = ordered[0];
  const maximum = ordered[count - 1];
  const mean = truncDiv(total * 100, count);
  let median;
  if (count % 2 === 1) {
    median = ordered[Math.floor(count / 2)] * 100;
  } else {
    median = (ordered[count / 2 - 1] + ordered[count / 2]) * 50;
  }
  const counts = new Map();
  for (let index = 0; index < count; index += 1) {
    const value = ordered[index];
    counts.set(value, (counts.get(value) || 0) + 1);
  }
  let mode = ordered[0];
  let best = 0;
  for (let index = 0; index < count; index += 1) {
    const value = ordered[index];
    if (counts.get(value) > best) {
      best = counts.get(value);
      mode = value;
    }
  }
  return {
    count: count,
    sum: total,
    min: minimum,
    max: maximum,
    mean: mean,
    median: median,
    mode: mode,
    range: maximum - minimum,
  };
}

function doSummary(store, tokens) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const name = tokens[1];
  if (!parser.isIdent(name)) {
    return "ERR BAD_ARG";
  }
  const dataset = store.find(name);
  if (dataset === null) {
    return "ERR NO_DS";
  }
  if (dataset.size() === 0) {
    return "ERR NO_DATA";
  }
  const values = [];
  for (let index = 0; index < dataset.records.length; index += 1) {
    values.push(dataset.records[index].value);
  }
  const stats = computeSummary(values);
  return "OK SUMMARY " + name + " count=" + String(stats.count) +
    " sum=" + String(stats.sum) + " min=" + String(stats.min) +
    " max=" + String(stats.max) + " mean=" + formatScaled(stats.mean) +
    " median=" + formatScaled(stats.median) + " mode=" + String(stats.mode) +
    " range=" + String(stats.range);
}

function doGroups(store, tokens) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const name = tokens[1];
  if (!parser.isIdent(name)) {
    return "ERR BAD_ARG";
  }
  const dataset = store.find(name);
  if (dataset === null) {
    return "ERR NO_DS";
  }
  const total = dataset.size();
  if (total === 0) {
    return "ERR NO_DATA";
  }
  const counts = new Map();
  for (let index = 0; index < dataset.records.length; index += 1) {
    const record = dataset.records[index];
    counts.set(record.group, (counts.get(record.group) || 0) + 1);
  }
  const distinct = counts.size;
  const rows = Array.from(counts.entries());
  rows.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    if (left[0] < right[0]) {
      return -1;
    }
    if (left[0] > right[0]) {
      return 1;
    }
    return 0;
  });
  const lines = ["OK GROUPS " + String(distinct)];
  for (let index = 0; index < rows.length; index += 1) {
    const label = rows[index][0];
    const hits = rows[index][1];
    const percent = Math.floor(hits * 10000 / total);
    lines.push("GROUP " + label + " " + String(hits) + " " + String(percent));
  }
  lines.push("END");
  return lines.join("\n");
}

module.exports = {
  truncDiv,
  formatScaled,
  computeSummary,
  doSummary,
  doGroups,
};
