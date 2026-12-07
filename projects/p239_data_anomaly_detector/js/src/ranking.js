"use strict";

function truncDiv(numer, denom) {
  if (denom <= 0) {
    return 0;
  }
  if (numer >= 0) {
    return Math.floor(numer / denom);
  }
  return -Math.floor(-numer / denom);
}

function sortValues(values) {
  const copy = values.slice();
  copy.sort((left, right) => left - right);
  return copy;
}

function medianOf(values) {
  const n = values.length;
  if (n === 0) {
    return 0;
  }
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return values[mid];
  }
  return truncDiv(values[mid - 1] + values[mid], 2);
}

function percentileAt(values, percent) {
  const n = values.length;
  if (n === 0) {
    return 0;
  }
  const span = (n - 1) * percent;
  let index = Math.floor(span / 100);
  if (index < 0) {
    index = 0;
  }
  if (index > n - 1) {
    index = n - 1;
  }
  return values[index];
}

function rankScores(entries, limit) {
  const ordered = entries.slice();
  ordered.sort((left, right) => {
    if (left[2] !== right[2]) {
      return right[2] - left[2];
    }
    if (left[0] === right[0]) {
      return 0;
    }
    return left[0] < right[0] ? -1 : 1;
  });
  let cut = limit;
  if (cut < 0) {
    cut = 0;
  }
  if (cut > ordered.length) {
    cut = ordered.length;
  }
  return ordered.slice(0, cut);
}

function scoreOf(deviation, denominator) {
  const base = denominator > 0 ? denominator : 1;
  return Math.floor((deviation * 1000) / base);
}

module.exports = {
  truncDiv,
  sortValues,
  medianOf,
  percentileAt,
  rankScores,
  scoreOf,
};
