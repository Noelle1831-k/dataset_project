"use strict";

const SEV_WEIGHTS = { LOW: 20, MED: 45, HIGH: 75, CRIT: 100 };
const SEV_ORDER = ["LOW", "MED", "HIGH", "CRIT"];
const OPEN = "open";
const CLOSED = "closed";
const MAX_ASSETS = 512;
const MAX_FINDINGS = 2048;

function findingRisk(cvss, sev) {
  return Math.floor((cvss * SEV_WEIGHTS[sev]) / 100);
}

function createAsset(assetId, host, crit) {
  return { assetId, host, crit, findings: Object.create(null) };
}

function createFinding(assetId, cve, sev, cvss) {
  return { assetId, cve, sev, cvss, status: OPEN, risk: findingRisk(cvss, sev) };
}

function openRows(asset) {
  const rows = [];
  const keys = Object.keys(asset.findings).sort();
  for (let i = 0; i < keys.length; i += 1) {
    const row = asset.findings[keys[i]];
    if (row.status === OPEN) {
      rows.push(row);
    }
  }
  return rows;
}

function closedCount(asset) {
  return Object.keys(asset.findings).length - openRows(asset).length;
}

function assetRisk(asset) {
  let total = 0;
  const rows = openRows(asset);
  for (let i = 0; i < rows.length; i += 1) {
    total += rows[i].risk;
  }
  return total;
}

function posture(asset) {
  return Math.max(0, 100 - assetRisk(asset));
}

function topSeverity(asset) {
  let best = null;
  const rows = openRows(asset);
  for (let i = 0; i < rows.length; i += 1) {
    const sev = rows[i].sev;
    if (best === null || SEV_WEIGHTS[sev] > SEV_WEIGHTS[best]) {
      best = sev;
    }
  }
  return best === null ? "NONE" : best;
}

function validateAsset(rawId, rawHost, crit) {
  if (rawId === null || rawHost === null) {
    return { ok: false, code: "ARG" };
  }
  return { ok: true, asset: createAsset(rawId, rawHost, crit) };
}

function validateFinding(assetId, cve, sev, cvss) {
  if (assetId === null || cve === null || sev === null || cvss === null) {
    return { ok: false, code: "ARG" };
  }
  return { ok: true, finding: createFinding(assetId, cve, sev, cvss) };
}

module.exports = {
  SEV_WEIGHTS,
  SEV_ORDER,
  OPEN,
  CLOSED,
  MAX_ASSETS,
  MAX_FINDINGS,
  findingRisk,
  createAsset,
  createFinding,
  openRows,
  closedCount,
  assetRisk,
  posture,
  topSeverity,
  validateAsset,
  validateFinding,
};
