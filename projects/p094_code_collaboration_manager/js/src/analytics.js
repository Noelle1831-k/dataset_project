"use strict";

const ps = require("./parser");

function medianValue(values) {
  if (values.length === 0) {
    return 0;
  }
  values.sort((a, b) => a - b);
  const count = values.length;
  if (count % 2 === 1) {
    return values[Math.floor(count / 2)];
  }
  const left = values[count / 2 - 1];
  const right = values[count / 2];
  return Math.floor((left + right) / 2);
}

function busiestDev(store) {
  const ordered = Array.from(store.devs.values());
  ordered.sort((a, b) => (a.did < b.did ? -1 : a.did > b.did ? 1 : 0));
  let best = null;
  for (const dev of ordered) {
    if (best === null || dev.commits > best.commits) {
      best = dev;
    }
  }
  return best === null ? "-" : best.did;
}

function handleStats(store, tokens) {
  if (!ps.expect(tokens, 1)) {
    return "ERR SYNTAX";
  }
  const sizes = [];
  for (const item of store.files.values()) {
    sizes.push(item.lines);
  }
  let total = 0;
  for (const value of sizes) {
    total += value;
  }
  const mean = sizes.length === 0 ? 0 : Math.floor(total / sizes.length);
  const changed = store.totalChanged();
  const churn = total > 0 ? Math.floor((changed * 10000) / total) : 0;
  return "STATS devs=" + store.devs.size + " files=" + sizes.length + " commits=" + store.totalCommits +
    " lines=" + total + " mean=" + mean + " median=" + medianValue(sizes) +
    " churn=" + churn + " top=" + busiestDev(store);
}

module.exports = { medianValue, busiestDev, handleStats };
