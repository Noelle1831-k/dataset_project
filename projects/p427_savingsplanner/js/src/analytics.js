"use strict";

const PROGRESS_CAP = 10000;

function progressBps(balance, target) {
  if (target <= 0) {
    if (balance > 0) {
      return PROGRESS_CAP;
    }
    return 0;
  }
  const raw = Math.floor((balance * 10000) / target);
  if (raw > PROGRESS_CAP) {
    return PROGRESS_CAP;
  }
  return raw;
}

function reportLines(store) {
  const accounts = store.count();
  const totals = store.totals();
  let met = 0;
  let sumBps = 0;
  for (const acc of store.accounts.values()) {
    sumBps += progressBps(acc.balance, acc.target);
    if (acc.target > 0 && acc.balance >= acc.target) {
      met += 1;
    }
  }
  let bps = 0;
  if (accounts > 0) {
    bps = Math.floor(sumBps / accounts);
  }
  return [
    "REPORT accounts=" + String(accounts) + " balance=" + String(totals.balance)
    + " target=" + String(totals.target) + " met=" + String(met)
    + " bps=" + String(bps),
  ];
}

function statsLines(store) {
  const values = store.balances();
  const n = values.length;
  if (n === 0) {
    return ["STATS n=0 min=0 max=0 mean=0 median=0"];
  }
  let total = 0;
  for (const v of values) {
    total += v;
  }
  const mean = Math.floor(total / n);
  const mid = Math.floor(n / 2);
  let median = 0;
  if (n % 2 === 1) {
    median = values[mid];
  } else {
    median = Math.floor((values[mid - 1] + values[mid]) / 2);
  }
  return [
    "STATS n=" + String(n) + " min=" + String(values[0]) + " max="
    + String(values[n - 1]) + " mean=" + String(mean) + " median="
    + String(median),
  ];
}

module.exports = { PROGRESS_CAP, progressBps, reportLines, statsLines };
