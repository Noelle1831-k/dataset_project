"use strict";

const { progressBps } = require("./analytics");

function rankKey(acc) {
  return {
    bps: progressBps(acc.balance, acc.target),
    balance: acc.balance,
    id: acc.id,
  };
}

function compareRanked(a, b) {
  if (a.bps !== b.bps) {
    return b.bps - a.bps;
  }
  if (a.balance !== b.balance) {
    return b.balance - a.balance;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function topAccounts(store, limit) {
  const rows = store.snapshot().map((acc) => {
    const key = rankKey(acc);
    return { acc: acc, bps: key.bps, balance: key.balance, id: key.id };
  });
  rows.sort(compareRanked);
  let take = limit;
  if (take > rows.length) {
    take = rows.length;
  }
  const picked = [];
  let i = 0;
  while (i < take) {
    picked.push(rows[i]);
    i += 1;
  }
  return picked;
}

function renderTop(store, limit) {
  const picked = topAccounts(store, limit);
  const lines = ["TOPLIST " + String(picked.length)];
  let pos = 1;
  for (const row of picked) {
    lines.push(
      "TOP " + String(pos) + " " + row.id + " " + String(row.bps) + " "
      + String(row.balance)
    );
    pos += 1;
  }
  return lines;
}

module.exports = { rankKey, topAccounts, renderTop };
