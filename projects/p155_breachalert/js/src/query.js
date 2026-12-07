"use strict";

const ALERT_RISK = 9000;

function row(item) {
  return "ROW " + item.iid + " " + item.sev + " " + item.risk + " " + item.asset + " " + item.state;
}

function cmdQuery(store, state, minRisk) {
  const rows = [];
  for (let i = 0; i < store.items.length; i += 1) {
    const item = store.items[i];
    if (state !== "*" && item.state !== state) {
      continue;
    }
    if (item.risk < minRisk) {
      continue;
    }
    rows.push(item);
  }
  const lines = ["OK " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(row(rows[i]));
  }
  return lines;
}

function cmdScan(store, prefix, minRisk) {
  const rows = [];
  for (const item of store.items) {
    if (!item.asset.startsWith(prefix) || item.risk < minRisk) {
      continue;
    }
    rows.push(item);
  }
  rows.sort((a, b) => b.risk - a.risk || a.iid - b.iid);
  const lines = ["OK " + rows.length];
  for (const item of rows) {
    lines.push(row(item));
  }
  return lines;
}

function cmdAlerts(store) {
  const rows = [];
  for (const item of store.items) {
    if (item.state === "OPEN" && item.risk >= ALERT_RISK) {
      rows.push(item);
    }
  }
  rows.sort((a, b) => b.risk - a.risk || a.iid - b.iid);
  const lines = ["OK " + rows.length];
  for (const item of rows) {
    lines.push("ALERT " + item.iid + " " + item.risk + " " + item.asset);
  }
  return lines;
}

module.exports = { ALERT_RISK, cmdQuery, cmdScan, cmdAlerts };
