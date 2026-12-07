const { MAX_HASH, MAX_ID, MAX_RISK, MIN_ID, parseInteger, validCode, validKind, validName } = require("./parser");
const { push } = require("./history");
const { Asset } = require("./store");

function addAsset(store, history, args) {
  if (args.length !== 5) {
    return "ERR ARG";
  }
  const assetId = parseInteger(args[0], MIN_ID, MAX_ID);
  const risk = parseInteger(args[3], 0, MAX_RISK);
  const baseline = parseInteger(args[4], 0, MAX_HASH);
  if (assetId === null || risk === null || baseline === null) {
    return "ERR ARG";
  }
  if (!validName(args[1]) || !validKind(args[2])) {
    return "ERR ARG";
  }
  if (store.find(assetId) !== undefined) {
    return "ERR EXISTS";
  }
  push(history, store, "ADD", assetId);
  store.addAsset(new Asset(assetId, args[1], args[2], risk, baseline));
  return "OK ADD " + String(assetId) + " " + String(risk) + " " + String(baseline);
}

function scanAsset(store, history, args) {
  if (args.length !== 3) {
    return "ERR ARG";
  }
  let assetId = parseInteger(args[0], MIN_ID, MAX_ID);
  let severity = parseInteger(args[2], 1, 5);
  if (assetId === null || severity === null || !validCode(args[1])) {
    return "ERR ARG";
  }
  if (store.find(assetId) === undefined) {
    return "ERR NOT_FOUND";
  }
  push(history, store, "SCAN", assetId);
  const asset = store.find(assetId);
  const points = severity * 10;
  asset.findings += 1;
  asset.threatPoints += points;
  if (severity > asset.maxSeverity) {
    asset.maxSeverity = severity;
  }
  if (severity >= 4) {
    store.addAlert(assetId, "THREAT", severity, args[1]);
  }
  return "OK SCAN " + String(assetId) + " " + String(points) + " " + String(asset.findings);
}

function verifyAsset(store, history, args) {
  if (args.length !== 2) {
    return "ERR ARG";
  }
  const assetId = parseInteger(args[0], MIN_ID, MAX_ID);
  const suppliedHash = parseInteger(args[1], 0, MAX_HASH);
  if (assetId === null || suppliedHash === null) {
    return "ERR ARG";
  }
  const asset = store.find(assetId);
  if (asset === undefined) {
    return "ERR NOT_FOUND";
  }
  push(history, store, "VERIFY", assetId);
  asset.verifyCount += 1;
  asset.lastHash = suppliedHash;
  let status = "SAME";
  if (suppliedHash === asset.baselineHash) {
    asset.tampered = 0;
  } else {
    asset.tampered = 1;
    asset.drift += 1;
    store.addAlert(assetId, "INTEGRITY", 3, "HASH_CHANGED");
    status = "CHANGED";
  }
  return "OK VERIFY " + String(assetId) + " " + status + " " + String(asset.drift);
}

function updateAsset(store, history, args) {
  if (args.length !== 2) {
    return "ERR ARG";
  }
  let assetId = parseInteger(args[0], MIN_ID, MAX_ID);
  let newRisk = parseInteger(args[1], 0, MAX_RISK);
  if (assetId === null || newRisk === null) {
    return "ERR ARG";
  }
  const asset = store.find(assetId);
  if (asset === undefined) {
    return "ERR NOT_FOUND";
  }
  const oldRisk = asset.risk;
  push(history, store, "UPDATE", assetId);
  asset.risk = newRisk;
  return "OK UPDATE " + String(assetId) + " " + String(oldRisk) + " " + String(newRisk);
}

function deleteAsset(store, history, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const assetId = parseInteger(args[0], MIN_ID, MAX_ID);
  if (assetId === null) {
    return "ERR ARG";
  }
  if (store.find(assetId) === undefined) {
    return "ERR NOT_FOUND";
  }
  push(history, store, "DELETE", assetId);
  store.remove(assetId);
  return "OK DELETE " + String(assetId);
}

module.exports = { addAsset, scanAsset, verifyAsset, updateAsset, deleteAsset };
