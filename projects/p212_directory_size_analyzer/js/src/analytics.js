"use strict";

function middleValue(sizes) {
  const count = sizes.length;
  if (count === 0) {
    return 0;
  }
  if (count % 2 === 1) {
    return sizes[Math.floor(count / 2)];
  }
  const left = sizes[count / 2 - 1];
  const right = sizes[count / 2];
  return Math.floor((left + right) / 2);
}

function computeStats(store) {
  const rows = store.snapshot();
  const result = {
    count: rows.length,
    total: 0,
    mean: 0,
    median: 0,
    max: 0,
    min: 0,
    outliers: 0,
    maxdepth: 0,
  };
  if (rows.length === 0) {
    return result;
  }
  const sizes = [];
  let total = 0;
  let maximum = 0;
  let minimum = rows[0].size;
  let maxdepth = 0;
  for (let i = 0; i < rows.length; i += 1) {
    const record = rows[i];
    total += record.size;
    sizes.push(record.size);
    if (record.size > maximum) {
      maximum = record.size;
    }
    if (record.size < minimum) {
      minimum = record.size;
    }
    if (record.depth > maxdepth) {
      maxdepth = record.depth;
    }
  }
  const mean = Math.floor(total / rows.length);
  sizes.sort((left, right) => left - right);
  const limit = mean * 2;
  let outliers = 0;
  for (let i = 0; i < sizes.length; i += 1) {
    if (sizes[i] > limit) {
      outliers += 1;
    }
  }
  result.total = total;
  result.mean = mean;
  result.median = middleValue(sizes);
  result.max = maximum;
  result.min = minimum;
  result.outliers = outliers;
  result.maxdepth = maxdepth;
  return result;
}

function formatStats(values) {
  return `OK STATS ${values.count} ${values.total} ${values.mean} ${values.median} ${values.max} ${values.min} ${values.outliers} ${values.maxdepth}`;
}

module.exports = { middleValue, computeStats, formatStats };
