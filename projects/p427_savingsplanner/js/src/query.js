"use strict";

const { progressBps } = require("./analytics");

function matchesPrefix(id, prefix) {
  if (prefix === "-") {
    return true;
  }
  return id.startsWith(prefix);
}

function queryAccounts(store, prefix) {
  const rows = [];
  for (const acc of store.snapshot()) {
    if (matchesPrefix(acc.id, prefix)) {
      rows.push(acc);
    }
  }
  const lines = ["QLIST " + String(rows.length)];
  for (const acc of rows) {
    const bps = progressBps(acc.balance, acc.target);
    lines.push(
      "Q " + acc.id + " " + String(acc.balance) + " "
      + String(acc.target) + " " + String(bps)
    );
  }
  return lines;
}

module.exports = { matchesPrefix, queryAccounts };
