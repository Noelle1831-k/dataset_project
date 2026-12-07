"use strict";

const { bestItem } = require("./ranking");

function totals(items) {
  const acc = [];
  for (let i = 0; i < items.length; i += 1) {
    acc.push(items[i].total());
  }
  return acc;
}

function meanValue(valueSum, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(valueSum / count);
}

function medianValue(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort((a, b) => a - b);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function bucketCategories(items) {
  const buckets = {};
  for (let i = 0; i < items.length; i += 1) {
    const item = items[i];
    if (!Object.prototype.hasOwnProperty.call(buckets, item.cat)) {
      buckets[item.cat] = [1, item.total()];
    } else {
      buckets[item.cat][0] += 1;
      buckets[item.cat][1] += item.total();
    }
  }
  const entries = [];
  const keys = Object.keys(buckets);
  for (let i = 0; i < keys.length; i += 1) {
    entries.push([keys[i], buckets[keys[i]][0], buckets[keys[i]][1]]);
  }
  entries.sort((a, b) => {
    if (a[2] !== b[2]) {
      return a[2] > b[2] ? -1 : 1;
    }
    if (a[0] !== b[0]) {
      return a[0] < b[0] ? -1 : 1;
    }
    return 0;
  });
  return entries;
}

function runStats(store) {
  const items = store.allItems();
  const count = items.length;
  const qtySum = store.totalQty();
  const valueSum = store.totalValue();
  const expired = store.countExpired();
  const active = count - expired;
  const out = ["STATS " + count + " " + qtySum + " " + valueSum + " " + active + " " + expired];
  out.push("MEAN " + meanValue(valueSum, count));
  out.push("MEDIAN " + medianValue(totals(items)));
  const top = bestItem(items);
  if (top === undefined) {
    out.push("TOP 0 0");
  } else {
    out.push("TOP " + top.itemId + " " + top.total());
  }
  const entries = bucketCategories(items);
  out.push("CATS " + entries.length);
  for (let i = 0; i < entries.length; i += 1) {
    out.push("CAT " + entries[i][0] + " " + entries[i][1] + " " + entries[i][2]);
  }
  return out;
}

module.exports = { totals, meanValue, medianValue, bucketCategories, runStats };
