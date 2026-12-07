"use strict";

const KINDS = ["HOST", "SERVER", "NETWORK", "IDENTITY", "DATA"];
const STATUSES = ["SAFE", "WATCH", "ALERT"];
const RISK_CAP = 10000;

function normalizeKind(raw) {
  const value = String(raw).toUpperCase();
  return KINDS.indexOf(value) >= 0 ? value : undefined;
}

function createAsset(assetId, kind, criticality, exposure, threat) {
  const asset = { assetId, kind, criticality, exposure, threat };
  return invariantOk(asset) ? asset : null;
}

function cloneAsset(asset) {
  return {
    assetId: asset.assetId,
    kind: asset.kind,
    criticality: asset.criticality,
    exposure: asset.exposure,
    threat: asset.threat,
  };
}

function invariantOk(asset) {
  if (KINDS.indexOf(asset.kind) < 0) {
    return false;
  }
  if (asset.criticality < 1 || asset.criticality > 5) {
    return false;
  }
  if (asset.exposure < 0 || asset.exposure > 10000) {
    return false;
  }
  if (asset.threat < 0 || asset.threat > 100) {
    return false;
  }
  return true;
}

function riskOf(asset) {
  const raw = asset.criticality * 900 + Math.floor(asset.exposure / 2) + asset.threat * 15;
  return raw < RISK_CAP ? raw : RISK_CAP;
}

function statusOf(asset) {
  return classify(riskOf(asset));
}

function classify(score) {
  if (score >= 7000) {
    return "ALERT";
  }
  if (score >= 4000) {
    return "WATCH";
  }
  return "SAFE";
}

module.exports = {
  KINDS,
  STATUSES,
  RISK_CAP,
  normalizeKind,
  createAsset,
  cloneAsset,
  invariantOk,
  riskOf,
  statusOf,
  classify,
};
