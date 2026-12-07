"use strict";

const { VALUE_MIN, VALUE_MAX } = require("./parser");

function comparePairs(left, right) {
  if (left[1] !== right[1]) {
    return left[1] < right[1] ? -1 : 1;
  }
  if (left[0] === right[0]) {
    return 0;
  }
  return left[0] < right[0] ? -1 : 1;
}

function sortedPairs(pairs) {
  const copy = pairs.slice();
  copy.sort(comparePairs);
  return copy;
}

function inRange(pair, low, high) {
  return pair[1] >= low && pair[1] <= high;
}

function scan(dataset, low, high) {
  const result = [];
  const all = dataset.pairs();
  for (let i = 0; i < all.length; i += 1) {
    if (inRange(all[i], low, high)) {
      result.push(all[i]);
    }
  }
  return sortedPairs(result);
}

function boundsValid(low, high) {
  if (low > high) {
    return false;
  }
  if (low < VALUE_MIN || high > VALUE_MAX) {
    return false;
  }
  return true;
}

function formatListing(pairs) {
  const lines = ["COUNT " + String(pairs.length)];
  for (let i = 0; i < pairs.length; i += 1) {
    lines.push(pairs[i][0] + " " + String(pairs[i][1]));
  }
  return lines;
}

function matchPrefix(dataset, prefix) {
  const hits = [];
  const all = dataset.pairs();
  for (let i = 0; i < all.length; i += 1) {
    if (all[i][0].startsWith(prefix)) {
      hits.push(all[i]);
    }
  }
  return sortedPairs(hits);
}

module.exports = {
  comparePairs,
  sortedPairs,
  inRange,
  scan,
  boundsValid,
  formatListing,
  matchPrefix,
};
