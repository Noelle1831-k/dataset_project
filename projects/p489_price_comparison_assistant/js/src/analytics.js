"use strict";

// Integer aggregate statistics for a single product.

function totalsOf(rows) {
  const values = [];
  for (const offer of rows) {
    values.push(offer.total());
  }
  return values;
}

function integerMean(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function integerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const n = ordered.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function meanAbsDeviation(values, mean) {
  if (values.length === 0) {
    return 0;
  }
  let acc = 0;
  for (const value of values) {
    if (value > mean) {
      acc += value - mean;
    } else {
      acc += mean - value;
    }
  }
  return Math.floor(acc / values.length);
}

function outlierCount(values) {
  if (values.length === 0) {
    return 0;
  }
  const mean = integerMean(values);
  const spread = meanAbsDeviation(values, mean);
  const ceiling = mean + spread * 2;
  let count = 0;
  for (const value of values) {
    if (value > ceiling) {
      count += 1;
    }
  }
  return count;
}

function topRetailer(rows) {
  const counts = new Map();
  for (const offer of rows) {
    if (!offer.buyable()) {
      continue;
    }
    if (counts.has(offer.retailer)) {
      counts.set(offer.retailer, counts.get(offer.retailer) + 1);
    } else {
      counts.set(offer.retailer, 1);
    }
  }
  let best = null;
  let bestCount = -1;
  for (const [name, n] of counts) {
    if (n > bestCount) {
      best = name;
      bestCount = n;
    } else if (n === bestCount && best !== null && name < best) {
      best = name;
    }
  }
  if (best === null) {
    return "-";
  }
  return best;
}

function report(product, allRows, buyableRows) {
  const values = totalsOf(buyableRows);
  const mean = integerMean(values);
  let low = 0;
  let high = 0;
  if (values.length > 0) {
    low = Math.min.apply(null, values);
    high = Math.max.apply(null, values);
  }
  const lines = [];
  lines.push("COUNT " + allRows.length);
  lines.push("BUYABLE " + values.length);
  lines.push("MIN " + low);
  lines.push("MAX " + high);
  lines.push("MEDIAN " + integerMedian(values));
  lines.push("MEAN " + mean);
  lines.push("OUTLIERS " + outlierCount(values));
  lines.push("TOP_RETAILER " + topRetailer(buyableRows));
  return lines;
}

function savings(baseTotal, bestTotal) {
  if (baseTotal <= 0) {
    return 0;
  }
  const delta = baseTotal - bestTotal;
  if (delta < 0) {
    return 0;
  }
  return Math.floor((delta * 10000) / baseTotal);
}

module.exports = {
  totalsOf,
  integerMean,
  integerMedian,
  meanAbsDeviation,
  outlierCount,
  topRetailer,
  report,
  savings
};
