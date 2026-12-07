"use strict";

const domain = require("./domain");

function compareStrings(a, b) {
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

function collectRows(registry) {
  const rows = [];
  const ids = registry.assetIds();
  for (let i = 0; i < ids.length; i += 1) {
    const asset = registry.find(ids[i]);
    const cves = Object.keys(asset.findings).sort();
    for (let j = 0; j < cves.length; j += 1) {
      rows.push(asset.findings[cves[j]]);
    }
  }
  return rows;
}

function compareRows(left, right) {
  if (left.cvss !== right.cvss) {
    return right.cvss - left.cvss;
  }
  const lw = domain.SEV_WEIGHTS[left.sev];
  const rw = domain.SEV_WEIGHTS[right.sev];
  if (lw !== rw) {
    return rw - lw;
  }
  const byCve = compareStrings(left.cve, right.cve);
  if (byCve !== 0) {
    return byCve;
  }
  return compareStrings(left.assetId, right.assetId);
}

function filterRows(registry, query) {
  const rows = [];
  const all = collectRows(registry);
  for (let i = 0; i < all.length; i += 1) {
    const row = all[i];
    if (query.sev !== null && row.sev !== query.sev) {
      continue;
    }
    if (query.assetId !== null && row.assetId !== query.assetId) {
      continue;
    }
    if (query.status !== null && row.status !== query.status) {
      continue;
    }
    if (query.cvssMin !== null && row.cvss < query.cvssMin) {
      continue;
    }
    rows.push(row);
  }
  rows.sort(compareRows);
  return rows;
}

function leaderboard(registry, limit) {
  const ranked = [];
  const ids = registry.assetIds();
  for (let i = 0; i < ids.length; i += 1) {
    const asset = registry.find(ids[i]);
    ranked.push({
      asset,
      risk: domain.assetRisk(asset),
      open: domain.openRows(asset).length,
    });
  }
  ranked.sort((left, right) => {
    if (left.risk !== right.risk) {
      return right.risk - left.risk;
    }
    if (left.open !== right.open) {
      return right.open - left.open;
    }
    return compareStrings(left.asset.assetId, right.asset.assetId);
  });
  return ranked.slice(0, limit);
}

function rowTotals(rows) {
  let opened = 0;
  let riskTotal = 0;
  for (let i = 0; i < rows.length; i += 1) {
    riskTotal += rows[i].risk;
    if (rows[i].status === domain.OPEN) {
      opened += 1;
    }
  }
  return { opened, riskTotal };
}

module.exports = { collectRows, compareStrings, filterRows, leaderboard, rowTotals };
